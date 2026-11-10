`timescale 1ns/1ps
module tb_rv64_runtime_boot_rom;
    localparam logic [34:0] BASE = 35'h0_800a_0000;
    logic clk = 0, rst_n = 0, scrub_request = 0;
    always #5 clk = ~clk;
    logic        awvalid, awready;
    logic [3:0]  awid;
    logic [34:0] awaddr;
    logic [7:0]  awlen;
    logic [2:0]  awsize;
    logic [1:0]  awburst;
    logic        wvalid, wready;
    logic [63:0] wdata;
    logic [7:0]  wstrb;
    logic        wlast;
    logic        bvalid, bready;
    logic [3:0]  bid;
    logic [1:0]  bresp;
    logic        arvalid, arready;
    logic [3:0]  arid;
    logic [34:0] araddr;
    logic [7:0]  arlen;
    logic [2:0]  arsize;
    logic [1:0]  arburst;
    logic [2:0]  arprot;
    logic        rvalid, rready;
    logic [3:0]  rid;
    logic [63:0] rdata;
    logic [1:0]  rresp;
    logic        rlast;
    logic        write_selected, read_selected;

    rv64_secure_local_ram #(
        .BASE_ADDR(BASE),
        .END_ADDR(BASE + 35'd131072),
        .EXECUTABLE(1'b0),
        .LOCK_WRITES_ON_EXEC(1'b0), .READ_ONLY(1'b1),
        .INIT_FILE("hardware_test_design/common/rv64/runtime.signed.hex")
    ) dut (
        .clk, .rst_n, .exec_enable(1'b1),
        .s_axi_awvalid(awvalid), .s_axi_awready(awready),
        .s_axi_awid(awid), .s_axi_awaddr(awaddr),
        .s_axi_awlen(awlen), .s_axi_awsize(awsize),
        .s_axi_awburst(awburst),
        .s_axi_wvalid(wvalid), .s_axi_wready(wready),
        .s_axi_wdata(wdata), .s_axi_wstrb(wstrb), .s_axi_wlast(wlast),
        .s_axi_bvalid(bvalid), .s_axi_bready(bready),
        .s_axi_bid(bid), .s_axi_bresp(bresp),
        .s_axi_arvalid(arvalid), .s_axi_arready(arready),
        .s_axi_arid(arid), .s_axi_araddr(araddr),
        .s_axi_arlen(arlen), .s_axi_arsize(arsize),
        .s_axi_arburst(arburst), .s_axi_arprot(arprot),
        .s_axi_rvalid(rvalid), .s_axi_rready(rready),
        .s_axi_rid(rid), .s_axi_rdata(rdata),
        .s_axi_rresp(rresp), .s_axi_rlast(rlast),
        .write_selected, .read_selected,
        .scrub_request, .scrub_epoch(1'b0),
        .firmware_quiesced(1'b1), .local_reset_active(1'b1),
        .scrub_busy(), .scrub_done(), .scrub_done_epoch(),
        .reload_unlock_request(1'b1), .reload_unlock_epoch(1'b0), .current_reset_epoch(1'b0),
        .reload_unlocked(),
        .write_lock_active()
    );

    task automatic read_check(input logic [34:0] addr, input logic instruction,
                               input logic [1:0] response, input logic [63:0] value);
        @(negedge clk); araddr=addr; arprot=instruction ? 3'b100 : 3'b000; arvalid=1;
        do @(posedge clk); while(!arready);
        @(negedge clk); arvalid=0;
        while(!rvalid) @(negedge clk);
        repeat(4) begin
            if(rresp !== response || rdata !== value || rid !== 4'h9 || !rlast)
                $fatal(1,"ROM read/backpressure data mismatch addr=%h got=%h resp=%h",addr,rdata,rresp);
            @(negedge clk);
        end
        rready=1; @(negedge clk); rready=0;
    endtask
    initial begin
        awvalid=0; awid=4'ha; awaddr=BASE; awlen=0; awsize=3; awburst=1;
        wvalid=0; wdata='0; wstrb='1; wlast=1; bready=0;
        arvalid=0; arid=4'h9; araddr=BASE; arlen=0; arsize=3; arburst=1;
        arprot=0; rready=0;
        repeat(4) @(negedge clk); rst_n=1;
        read_check(BASE,0,0,64'h01000001544c5843);
        read_check(BASE,1,2,0); // Instruction fetch denied even with exec_enable high.
        @(negedge clk); awvalid=1;
        do @(posedge clk); while(!awready);
        @(negedge clk); awvalid=0; wvalid=1;
        do @(posedge clk); while(!wready);
        @(negedge clk); wvalid=0;
        while(!bvalid) @(negedge clk);
        if(bresp !== 2'b10 || bid !== 4'ha) $fatal(1,"ROM write was not rejected");
        repeat(3) @(negedge clk);
        bready=1; @(negedge clk); bready=0;
        read_check(BASE,0,0,64'h01000001544c5843);
        scrub_request=1; repeat(20) @(negedge clk); scrub_request=0;
        read_check(BASE,0,0,64'h01000001544c5843);
        rst_n=0; repeat(3) @(negedge clk); rst_n=1;
        read_check(BASE,0,0,64'h01000001544c5843);
        read_check(BASE+131064,0,0,64'hffffffffffffffff);
        read_check(BASE+131072,0,2,0);
        // Burst crossing the upper boundary must not wrap to authenticated bytes.
        @(negedge clk); araddr=BASE+131064; arlen=1; arvalid=1;
        do @(posedge clk); while(!arready);
        @(negedge clk); arvalid=0;
        while(!rvalid) @(negedge clk);
        if(rresp !== 0 || rlast || rdata !== '1) $fatal(1,"last ROM beat invalid");
        rready=1; @(negedge clk); rready=0;
        if(!rvalid || rresp !== 2'b10 || !rlast || rdata !== 0)
            $fatal(1,"cross-boundary ROM read did not fail closed");
        rready=1; @(negedge clk);
        $display("PASS: initialized signed ROM; write/NX denial; backpressure; reset/scrub retention; bounds");
        $finish;
    end
    initial begin #100000; $fatal(1,"ROM test timed out"); end
endmodule
