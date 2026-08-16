`timescale 1ns/1ps

module reqfifo (
    input  logic                   wrclk,
    input  logic                   rdclk,
    input  logic                   aclr,
    input  logic                   wrreq,
    input  logic [674:0]           data,
    output logic [5:0]             wrusedw,
    output logic                   wrfull,
    output logic                   wrempty,
    input  logic                   rdreq,
    output logic [674:0]           q,
    output logic                   rdempty
);
    localparam int DATA_WIDTH = 675;
    localparam int DEPTH_WIDTH = 6;

    logic force_full = 1'b0;
    integer write_count = 0;
    logic [DATA_WIDTH-1:0] captured [0:7];

    assign wrusedw = '0;
    assign wrfull = force_full;
    assign wrempty = write_count == 0;
    assign q = '0;
    assign rdempty = 1'b1;

    always_ff @(posedge wrclk or posedge aclr) begin
        if (aclr) begin
            write_count <= 0;
            for (int i = 0; i < 8; i++)
                captured[i] <= '0;
        end else if (wrreq && !wrfull) begin
            captured[write_count] <= data;
            write_count <= write_count + 1;
        end
    end

    logic unused;
    assign unused = rdclk ^ rdreq;
endmodule

module tb_mc_reqfifo_input_register;
    import ddr_mc_top_common_pkg::*;

    logic ipclk = 1'b0;
    logic emifclk = 1'b0;
    always #5 ipclk = ~ipclk;
    always #7 emifclk = ~emifclk;

    logic ipresetn, emifresetn;
    logic i_mc_baseaddr_cl_valid, i_ram_init_done_ipclk;
    logic [MCTOP_MC_HA_DP_ADDR_WIDTH-1:0] i_mc_baseaddr_cl;
    t_reqfifo_data i_ip2reqfifo_new_req_ipclk;
    logic o_mem_cntrl_ready_post_ram_init_ipclk;
    logic o_cdc_reqfifo_full_ipclk, o_cdc_reqfifo_empty_ipclk;
    logic [5:0] o_cdc_reqfifo_fill_level_ipclk;
    logic i_from_rmw_clear_reqfifo_write_valid_emifclk;
    logic i_from_rmw_clear_reqfifo_read_valid_emifclk;
    logic i_from_rmw_memory_ready_emifclk;
    logic i_rmw2reqfifo_ren_emifclk;
    logic o_clocked_reqfifo_rdempty_emifclk;
    logic o_real_reqfifo_rdempty_emifclk;
    t_reqfifo_data o_reqfifo2rmw_new_req_emifclk;
    logic i_ram_init_wr_en_emifclk, i_ram_init_done_emifclk;
    logic i_rmw2raminit_ren_emifclk;
    logic [MCTOP_MEMCNTRL_ADDR_WIDTH-1:0] i_ram_init_addr_emifclk;
    logic [MC_LOCAL_AXI_WAC_ID_BW-1:0] i_ram_init_wr_id_emifclk;

    mc_single_chan_cdc_reqfifo_ver2 #(
        .REG_ON_REQFIFO_INPUT_EN(1),
        .REQFIFO_DEPTH_WIDTH(6),
        .REQFIFO_DATA_WIDTH(675)
    ) dut (.*);

    task automatic check(input logic condition, input string message);
        if (condition !== 1'b1)
            $fatal(1, "FAIL: %s", message);
        $display("PASS: %s", message);
    endtask

    task automatic send_request(input logic [45:0] address,
                                input logic [7:0] marker);
        @(negedge ipclk);
        while (!o_mem_cntrl_ready_post_ram_init_ipclk) @(negedge ipclk);
        i_ip2reqfifo_new_req_ipclk = '0;
        i_ip2reqfifo_new_req_ipclk.write = 1'b1;
        i_ip2reqfifo_new_req_ipclk.address = address;
        i_ip2reqfifo_new_req_ipclk.writedata[7:0] = marker;
        @(posedge ipclk);
        @(negedge ipclk);
        i_ip2reqfifo_new_req_ipclk = '0;
    endtask

    initial begin
        ipresetn = 1'b0;
        emifresetn = 1'b0;
        i_mc_baseaddr_cl_valid = 1'b0;
        i_ram_init_done_ipclk = 1'b0;
        i_mc_baseaddr_cl = '0;
        i_ip2reqfifo_new_req_ipclk = '0;
        i_from_rmw_clear_reqfifo_write_valid_emifclk = 1'b0;
        i_from_rmw_clear_reqfifo_read_valid_emifclk = 1'b0;
        i_from_rmw_memory_ready_emifclk = 1'b0;
        i_rmw2reqfifo_ren_emifclk = 1'b0;
        i_ram_init_wr_en_emifclk = 1'b0;
        i_ram_init_done_emifclk = 1'b1;
        i_rmw2raminit_ren_emifclk = 1'b0;
        i_ram_init_addr_emifclk = '0;
        i_ram_init_wr_id_emifclk = '0;
        dut.reqfifo_inst.force_full = 1'b0;

        repeat (3) @(posedge ipclk);
        ipresetn = 1'b1;
        emifresetn = 1'b1;
        i_ram_init_done_ipclk = 1'b1;
        i_mc_baseaddr_cl_valid = 1'b1;

        send_request(46'h100, 8'h11);
        @(posedge ipclk);
        #1;
        check(dut.reqfifo_inst.write_count == 1,
              "registered request writes after one staging cycle");

        // Accept 0x22 while ready, then fill the FIFO before the staged
        // request can write. The stage must retain valid and payload.
        @(negedge ipclk);
        i_ip2reqfifo_new_req_ipclk = '0;
        i_ip2reqfifo_new_req_ipclk.write = 1'b1;
        i_ip2reqfifo_new_req_ipclk.address = 46'h140;
        i_ip2reqfifo_new_req_ipclk.writedata[7:0] = 8'h22;
        @(posedge ipclk);
        #1;
        dut.reqfifo_inst.force_full = 1'b1;
        @(negedge ipclk);
        i_ip2reqfifo_new_req_ipclk = '0;
        repeat (3) begin
            @(posedge ipclk);
            #1;
            check(dut.write_or_read_active,
                  "staged valid holds while FIFO is full");
            check(dut.cdc_reqfifo_din_intf_ipclk.writedata[7:0] == 8'h22,
                  "staged payload holds while FIFO is full");
            check(dut.reqfifo_inst.write_count == 1,
                  "full FIFO accepts no staged write");
        end
        @(negedge ipclk);
        dut.reqfifo_inst.force_full = 1'b0;
        @(posedge ipclk);
        #1;
        check(dut.reqfifo_inst.captured[1][7:0] == 8'h22,
              "payload survives FIFO-full transition");

        send_request(46'h180, 8'h33);
        @(posedge ipclk);
        #1;
        check(dut.reqfifo_inst.write_count == 3,
              "registered stage neither drops nor duplicates requests");
        check(dut.reqfifo_inst.captured[0][7:0] == 8'h11 &&
              dut.reqfifo_inst.captured[1][7:0] == 8'h22 &&
              dut.reqfifo_inst.captured[2][7:0] == 8'h33,
              "registered stage preserves request order and payload");

        @(negedge ipclk);
        dut.reqfifo_inst.force_full = 1'b1;
        i_ip2reqfifo_new_req_ipclk = '0;
        i_ip2reqfifo_new_req_ipclk.write = 1'b1;
        i_ip2reqfifo_new_req_ipclk.writedata[7:0] = 8'h44;
        repeat (2) @(posedge ipclk);
        check(dut.reqfifo_inst.write_count == 3,
              "request presented while ready is low is not accepted");
        @(negedge ipclk);
        i_ip2reqfifo_new_req_ipclk = '0;
        ipresetn = 1'b0;
        @(posedge ipclk);
        #1;
        check(!dut.write_or_read_active,
              "reset clears the staged request valid bit");

        $display("ALL MC REQUEST INPUT REGISTER TESTS PASSED");
        $finish;
    end
endmodule
