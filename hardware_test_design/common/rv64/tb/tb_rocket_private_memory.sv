`timescale 1ns/1ps

// Functional smoke test for the generated Rocket hierarchy.  The only
// cacheable memory target presented to Rocket is a bounded private model; any
// request outside the private windows is a test failure.
module tb_rocket_private_memory;
    logic clock = 1'b0;
    logic reset = 1'b1;
    always #5 clock = ~clock;

    logic [11:0] mem_aw_id;
    logic [34:0] mem_aw_addr;
    logic [7:0] mem_aw_len;
    logic [2:0] mem_aw_size;
    logic [1:0] mem_aw_burst;
    logic mem_aw_valid, mem_aw_ready;
    logic [511:0] mem_w_data;
    logic [63:0] mem_w_strb;
    logic mem_w_valid, mem_w_ready, mem_w_last;
    logic mem_b_valid, mem_b_ready;
    logic [11:0] mem_b_id;
    logic [1:0] mem_b_resp;
    logic [11:0] mem_ar_id;
    logic [34:0] mem_ar_addr;
    logic [7:0] mem_ar_len;
    logic [2:0] mem_ar_size;
    logic [1:0] mem_ar_burst;
    logic mem_ar_valid, mem_ar_ready;
    logic mem_r_valid, mem_r_ready;
    logic [11:0] mem_r_id;
    logic [511:0] mem_r_data;
    logic [1:0] mem_r_resp;
    logic mem_r_last;

    logic [3:0] mmio_aw_id, mmio_ar_id;
    logic [34:0] mmio_aw_addr, mmio_ar_addr;
    logic [7:0] mmio_aw_len, mmio_ar_len;
    logic [2:0] mmio_aw_size, mmio_ar_size;
    logic [1:0] mmio_aw_burst, mmio_ar_burst;
    logic [3:0] mmio_aw_cache, mmio_ar_cache, mmio_aw_qos, mmio_ar_qos;
    logic [2:0] mmio_aw_prot, mmio_ar_prot;
    logic mmio_aw_lock, mmio_ar_lock;
    logic mmio_aw_valid, mmio_aw_ready, mmio_w_valid, mmio_w_ready;
    logic [63:0] mmio_w_data;
    logic [7:0] mmio_w_strb;
    logic mmio_w_last, mmio_b_valid, mmio_b_ready;
    logic [3:0] mmio_b_id;
    logic [1:0] mmio_b_resp;
    logic mmio_ar_valid, mmio_ar_ready, mmio_r_valid, mmio_r_ready;
    logic [3:0] mmio_r_id;
    logic [63:0] mmio_r_data;
    logic [1:0] mmio_r_resp;
    logic mmio_r_last;

    logic [511:0] private_memory [0:65535];
    logic [63:0] stage0 [0:511];
    logic [63:0] stage1 [0:16383];
    logic write_pending;
    logic [34:0] pending_write_addr;
    logic [11:0] pending_write_id;
    logic mmio_write_pending;
    logic [3:0] mmio_pending_write_id;
    logic [34:0] mmio_pending_write_addr;
    logic [31:0] boot_command;
    logic cxl_path_violation;
    logic stage1_main_fetch_seen;
    integer cycles;
    integer transactions;

    function automatic logic private_address(input logic [34:0] address);
        private_address = (address >= 35'h0_8000_0000) &&
                          (address < 35'h0_8040_0000);
    endfunction

    function automatic integer line_index(input logic [34:0] address);
        line_index = integer'((address - 35'h0_8000_0000) >> 6);
    endfunction

    initial begin
        for (int i = 0; i < 65536; i++) private_memory[i] = '0;
        $readmemh("firmware/stage0.hex", stage0);
        $readmemh("firmware/stage1.hex", stage1);
        for (int i = 0; i < 512; i++)
            private_memory[i / 8][(i % 8) * 64 +: 64] = stage0[i];
        for (int i = 0; i < 16384; i++)
            private_memory[64 + i / 8][(i % 8) * 64 +: 64] = stage1[i];
        repeat (5) @(posedge clock);
        reset = 1'b0;
    end

    assign mem_aw_ready = !write_pending && !mem_b_valid;
    assign mem_w_ready = write_pending;
    assign mem_ar_ready = !mem_r_valid;
    assign mmio_aw_ready = !mmio_write_pending && !mmio_b_valid;
    assign mmio_w_ready = mmio_write_pending;
    assign mmio_ar_ready = !mmio_r_valid;

    always_ff @(posedge clock or posedge reset) begin
        if (reset) begin
            write_pending <= 1'b0;
            pending_write_addr <= '0;
            pending_write_id <= '0;
            mem_b_valid <= 1'b0;
            mem_b_id <= '0;
            mem_b_resp <= 2'b00;
            mem_r_valid <= 1'b0;
            mem_r_id <= '0;
            mem_r_data <= '0;
            mem_r_resp <= 2'b00;
            mem_r_last <= 1'b0;
            mmio_write_pending <= 1'b0;
            mmio_pending_write_id <= '0;
            mmio_pending_write_addr <= '0;
            mmio_b_valid <= 1'b0;
            mmio_b_id <= '0;
            mmio_b_resp <= 2'b00;
            mmio_r_valid <= 1'b0;
            mmio_r_id <= '0;
            mmio_r_data <= '0;
            mmio_r_resp <= 2'b00;
            mmio_r_last <= 1'b1;
            boot_command <= 32'd0;
            cxl_path_violation <= 1'b0;
            stage1_main_fetch_seen <= 1'b0;
            cycles <= 0;
            transactions <= 0;
        end else begin
            cycles <= cycles + 1;
            if (mem_b_valid && mem_b_ready) mem_b_valid <= 1'b0;
            if (mem_r_valid && mem_r_ready) mem_r_valid <= 1'b0;
            if (mmio_b_valid && mmio_b_ready) mmio_b_valid <= 1'b0;
            if (mmio_r_valid && mmio_r_ready) mmio_r_valid <= 1'b0;

            if (mem_aw_valid && mem_aw_ready) begin
                write_pending <= 1'b1;
                pending_write_id <= mem_aw_id;
                pending_write_addr <= mem_aw_addr;
                if (!private_address(mem_aw_addr) || mem_aw_size != 3'd6)
                    cxl_path_violation <= 1'b1;
            end
            if (mem_w_valid && mem_w_ready) begin
                if (private_address(pending_write_addr)) begin
                    for (int i = 0; i < 64; i++)
                        if (mem_w_strb[i])
                            private_memory[line_index(pending_write_addr)][i * 8 +: 8] <=
                                mem_w_data[i * 8 +: 8];
                end
                mem_b_valid <= 1'b1;
                mem_b_id <= pending_write_id;
                mem_b_resp <= private_address(pending_write_addr) ? 2'b00 : 2'b10;
                write_pending <= 1'b0;
                transactions <= transactions + 1;
            end
            if (mem_ar_valid && mem_ar_ready) begin
                mem_r_valid <= 1'b1;
                mem_r_id <= mem_ar_id;
                mem_r_last <= 1'b1;
                if (private_address(mem_ar_addr) && mem_ar_size == 3'd6) begin
                    mem_r_data <= private_memory[line_index(mem_ar_addr)];
                    mem_r_resp <= 2'b00;
                end else begin
                    mem_r_data <= '0;
                    mem_r_resp <= 2'b10;
                    cxl_path_violation <= 1'b1;
                end
                transactions <= transactions + 1;
                if (mem_ar_addr >= 35'h0_8000_10c0 &&
                    mem_ar_addr < 35'h0_8000_1100)
                    stage1_main_fetch_seen <= 1'b1;
            end

            if (mmio_aw_valid && mmio_aw_ready) begin
                mmio_write_pending <= 1'b1;
                mmio_pending_write_id <= mmio_aw_id;
                mmio_pending_write_addr <= mmio_aw_addr;
            end
            if (mmio_w_valid && mmio_w_ready) begin
                if (mmio_pending_write_addr[11:0] == 12'h084)
                    boot_command <= mmio_w_data[31:0];
                mmio_b_valid <= 1'b1;
                mmio_b_id <= mmio_pending_write_id;
                mmio_b_resp <= 2'b00;
                mmio_write_pending <= 1'b0;
            end
            if (mmio_ar_valid && mmio_ar_ready) begin
                mmio_r_valid <= 1'b1;
                mmio_r_id <= mmio_ar_id;
                mmio_r_resp <= 2'b00;
                mmio_r_last <= 1'b1;
                case (mmio_ar_addr[11:0])
                    12'h080: mmio_r_data <= 64'd0; // boot state: reset locked
                    12'h088: mmio_r_data <= 64'd1; // boot status: zeroized
                    default: mmio_r_data <= 64'd0;
                endcase
            end
        end
    end

    DigitalTop dut (
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock(clock),
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset(reset),
        .resetctrl_hartIsInReset_0(1'b0),
        .debug_clock(clock), .debug_reset(reset),
        .debug_systemjtag_jtag_TCK(1'b0), .debug_systemjtag_jtag_TMS(1'b0),
        .debug_systemjtag_jtag_TDI(1'b0), .debug_systemjtag_reset(reset),
        .debug_dmactiveAck(1'b0),
        .mem_axi4_0_aw_ready(mem_aw_ready), .mem_axi4_0_aw_valid(mem_aw_valid),
        .mem_axi4_0_aw_bits_id(mem_aw_id), .mem_axi4_0_aw_bits_addr(mem_aw_addr),
        .mem_axi4_0_aw_bits_len(mem_aw_len), .mem_axi4_0_aw_bits_size(mem_aw_size),
        .mem_axi4_0_aw_bits_burst(mem_aw_burst), .mem_axi4_0_aw_bits_lock(),
        .mem_axi4_0_aw_bits_cache(), .mem_axi4_0_aw_bits_prot(),
        .mem_axi4_0_aw_bits_qos(), .mem_axi4_0_w_ready(mem_w_ready),
        .mem_axi4_0_w_valid(mem_w_valid), .mem_axi4_0_w_bits_data(mem_w_data),
        .mem_axi4_0_w_bits_strb(mem_w_strb), .mem_axi4_0_w_bits_last(mem_w_last),
        .mem_axi4_0_b_ready(mem_b_ready), .mem_axi4_0_b_valid(mem_b_valid),
        .mem_axi4_0_b_bits_id(mem_b_id), .mem_axi4_0_b_bits_resp(mem_b_resp),
        .mem_axi4_0_ar_ready(mem_ar_ready), .mem_axi4_0_ar_valid(mem_ar_valid),
        .mem_axi4_0_ar_bits_id(mem_ar_id), .mem_axi4_0_ar_bits_addr(mem_ar_addr),
        .mem_axi4_0_ar_bits_len(mem_ar_len), .mem_axi4_0_ar_bits_size(mem_ar_size),
        .mem_axi4_0_ar_bits_burst(mem_ar_burst), .mem_axi4_0_ar_bits_lock(),
        .mem_axi4_0_ar_bits_cache(), .mem_axi4_0_ar_bits_prot(),
        .mem_axi4_0_ar_bits_qos(), .mem_axi4_0_r_ready(mem_r_ready),
        .mem_axi4_0_r_valid(mem_r_valid), .mem_axi4_0_r_bits_id(mem_r_id),
        .mem_axi4_0_r_bits_data(mem_r_data), .mem_axi4_0_r_bits_resp(mem_r_resp),
        .mem_axi4_0_r_bits_last(mem_r_last),
        .mmio_axi4_0_aw_ready(mmio_aw_ready), .mmio_axi4_0_aw_valid(mmio_aw_valid),
        .mmio_axi4_0_aw_bits_id(mmio_aw_id), .mmio_axi4_0_aw_bits_addr(mmio_aw_addr),
        .mmio_axi4_0_aw_bits_len(mmio_aw_len), .mmio_axi4_0_aw_bits_size(mmio_aw_size),
        .mmio_axi4_0_aw_bits_burst(mmio_aw_burst), .mmio_axi4_0_aw_bits_lock(mmio_aw_lock),
        .mmio_axi4_0_aw_bits_cache(mmio_aw_cache), .mmio_axi4_0_aw_bits_prot(mmio_aw_prot),
        .mmio_axi4_0_aw_bits_qos(mmio_aw_qos), .mmio_axi4_0_w_ready(mmio_w_ready),
        .mmio_axi4_0_w_valid(mmio_w_valid), .mmio_axi4_0_w_bits_data(mmio_w_data),
        .mmio_axi4_0_w_bits_strb(mmio_w_strb), .mmio_axi4_0_w_bits_last(mmio_w_last),
        .mmio_axi4_0_b_ready(mmio_b_ready), .mmio_axi4_0_b_valid(mmio_b_valid),
        .mmio_axi4_0_b_bits_id(mmio_b_id), .mmio_axi4_0_b_bits_resp(mmio_b_resp),
        .mmio_axi4_0_ar_ready(mmio_ar_ready), .mmio_axi4_0_ar_valid(mmio_ar_valid),
        .mmio_axi4_0_ar_bits_id(mmio_ar_id), .mmio_axi4_0_ar_bits_addr(mmio_ar_addr),
        .mmio_axi4_0_ar_bits_len(mmio_ar_len), .mmio_axi4_0_ar_bits_size(mmio_ar_size),
        .mmio_axi4_0_ar_bits_burst(mmio_ar_burst), .mmio_axi4_0_ar_bits_lock(mmio_ar_lock),
        .mmio_axi4_0_ar_bits_cache(mmio_ar_cache), .mmio_axi4_0_ar_bits_prot(mmio_ar_prot),
        .mmio_axi4_0_ar_bits_qos(mmio_ar_qos), .mmio_axi4_0_r_ready(mmio_r_ready),
        .mmio_axi4_0_r_valid(mmio_r_valid), .mmio_axi4_0_r_bits_id(mmio_r_id),
        .mmio_axi4_0_r_bits_data(mmio_r_data), .mmio_axi4_0_r_bits_resp(mmio_r_resp),
        .mmio_axi4_0_r_bits_last(mmio_r_last), .custom_boot(1'b1),
        .serial_tl_0_in_valid(1'b0), .serial_tl_0_in_bits_phit('0),
        .serial_tl_0_out_ready(1'b1), .serial_tl_0_clock_in(clock),
        .uart_0_rxd(1'b1)
    );

    always_ff @(posedge clock) begin
        if (!reset && cxl_path_violation)
            $fatal(1, "Rocket issued a request outside the private memory window");
        if (!reset && stage1_main_fetch_seen && cycles > 20000) begin
            if (cxl_path_violation)
                $fatal(1, "private-memory boundary violation");
            $display("rocket-private-memory: PASS stage1_main_fetch=1 transactions=%0d", transactions);
            $finish;
        end
    end

    initial begin
        repeat (2000000) @(posedge clock);
        $fatal(1, "Rocket private-memory smoke test timed out");
    end
endmodule
