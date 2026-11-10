`timescale 1ns/1ps

module cxltee_dcache_reset_monitor (
    input logic clock, input logic reset, input logic auto_out_c_valid,
    input logic resetting, input logic pstore1_valid_likely,
    input logic [63:0] pstore1_data
);
    logic dirty_old_seen, initial_reset_complete, local_reset_seen;
    logic resetting_seen, resetting_finished;
    initial begin
        dirty_old_seen = 1'b0;
        initial_reset_complete = 1'b0;
        local_reset_seen = 1'b0;
        resetting_seen = 1'b0;
        resetting_finished = 1'b0;
    end
    always_ff @(posedge clock) begin
        if (reset) begin
            if (initial_reset_complete)
                local_reset_seen <= 1'b1;
            resetting_seen <= 1'b0;
            resetting_finished <= 1'b0;
        end else begin
            initial_reset_complete <= 1'b1;
            if (pstore1_valid_likely &&
                pstore1_data == 64'h1122_3344_5566_7788)
                dirty_old_seen <= 1'b1;
            if (resetting) resetting_seen <= 1'b1;
            if (resetting_seen && !resetting) resetting_finished <= 1'b1;
        end
    end
endmodule

module cxltee_icache_reset_monitor (
    input logic clock, input logic reset, input logic s1_valid,
    input logic s2_valid, input logic refill_valid,
    input logic [511:0] vb_array
);
    logic initial_reset_complete, local_reset_seen, clear_seen;
    initial begin
        initial_reset_complete = 1'b0;
        local_reset_seen = 1'b0;
        clear_seen = 1'b0;
    end
    always_ff @(posedge clock)
        if (reset && initial_reset_complete) begin
            local_reset_seen <= 1'b1;
            clear_seen <= !s1_valid && !s2_valid && !refill_valid &&
                          (vb_array == 512'b0);
        end else if (!reset) begin
            initial_reset_complete <= 1'b1;
        end
endmodule

module cxltee_inclusive_reset_monitor (
    input logic clock, input logic reset, input logic auto_out_c_valid
);
    logic initial_reset_complete, reset_seen;
    initial begin
        initial_reset_complete = 1'b0;
        reset_seen = 1'b0;
    end
    always_ff @(posedge clock)
        if (reset && initial_reset_complete)
            reset_seen <= 1'b1;
        else if (!reset)
            initial_reset_complete <= 1'b1;
endmodule

module cxltee_directory_reset_monitor (
    input logic clock, input logic reset, input logic io_ready
);
    logic wipe_started, wipe_complete;
    initial begin
        wipe_started = 1'b0;
        wipe_complete = 1'b0;
    end
    always_ff @(posedge clock) begin
        if (reset) begin
            wipe_started <= 1'b0;
            wipe_complete <= 1'b0;
        end else begin
            if (!io_ready) wipe_started <= 1'b1;
            if (wipe_started && io_ready) wipe_complete <= 1'b1;
        end
    end
endmodule

module cxltee_rocket_commit_monitor (
    input logic clock, input logic reset, input logic rf_wen,
    input logic [4:0] rf_waddr, input logic [63:0] rf_wdata,
    input logic [39:0] wb_reg_pc, input logic wb_reg_valid,
    input logic [31:0] wb_reg_inst
);
    logic restarted_new_seen, restarted_old_seen;
    logic recovery_instruction_seen, initial_reset_complete;
    logic local_reset_seen, restart_started;
    logic reporting_store_seen;
    initial begin
        restarted_new_seen = 1'b0;
        restarted_old_seen = 1'b0;
        recovery_instruction_seen = 1'b0;
        initial_reset_complete = 1'b0;
        local_reset_seen = 1'b0;
        restart_started = 1'b0;
        reporting_store_seen = 1'b0;
    end
    always_ff @(posedge clock) begin
        if (reset) begin
            if (initial_reset_complete)
                local_reset_seen <= 1'b1;
        end else begin
            initial_reset_complete <= 1'b1;
            if (local_reset_seen)
                restart_started <= 1'b1;
            if (restart_started && rf_wen && rf_waddr == 5'd30 &&
                wb_reg_pc == 40'h0_8000_0008 &&
                rf_wdata == 64'h0000_0000_8002_00c0)
                recovery_instruction_seen <= 1'b1;
            if (restart_started && recovery_instruction_seen &&
                rf_wen && rf_waddr == 5'd10 &&
                rf_wdata == 64'h8877_6655_4433_2211)
                restarted_new_seen <= 1'b1;
            if (restart_started && rf_wen &&
                rf_wdata == 64'h1122_3344_5566_7788)
                restarted_old_seen <= 1'b1;
            if (restart_started && wb_reg_valid &&
                wb_reg_pc >= 40'h0_8000_0000 &&
                wb_reg_pc < 40'h0_8000_0040 &&
                wb_reg_inst[6:0] == 7'b0100011)
                reporting_store_seen <= 1'b1;
        end
    end
endmodule

bind DCache cxltee_dcache_reset_monitor u_cxltee_dcache_reset_monitor (
    .clock(clock), .reset(reset), .auto_out_c_valid(auto_out_c_valid),
    .resetting(resetting), .pstore1_valid_likely(pstore1_valid_likely),
    .pstore1_data(pstore1_data));
bind ICache cxltee_icache_reset_monitor u_cxltee_icache_reset_monitor (
    .clock(clock), .reset(reset), .s1_valid(s1_valid), .s2_valid(s2_valid),
    .refill_valid(refill_valid), .vb_array(vb_array));
bind InclusiveCache cxltee_inclusive_reset_monitor u_cxltee_inclusive_reset_monitor (
    .clock(clock), .reset(reset), .auto_out_c_valid(auto_out_c_valid));
bind Directory cxltee_directory_reset_monitor u_cxltee_directory_reset_monitor (
    .clock(clock), .reset(reset), .io_ready(io_ready));
bind Rocket cxltee_rocket_commit_monitor u_cxltee_rocket_commit_monitor (
    .clock(clock), .reset(reset), .rf_wen(rf_wen), .rf_waddr(rf_waddr),
    .rf_wdata(rf_wdata), .wb_reg_pc(wb_reg_pc),
    .wb_reg_valid(wb_reg_valid), .wb_reg_inst(wb_reg_inst));

module tb_cxltee_digitaltop_cache_reset;
    localparam logic [34:0] BASE = 35'h0_8000_0000;
    localparam logic [34:0] STORE_ADDR = 35'h0_8001_0080;
    localparam logic [34:0] DELAYED_ADDR = 35'h0_8002_00c0;
    localparam logic [34:0] FLAG_ADDR = 35'h0_8003_0040;
    localparam logic [63:0] OLD = 64'h1122_3344_5566_7788;
    localparam logic [63:0] NEW = 64'h8877_6655_4433_2211;
    logic clock = 1'b0, reset = 1'b1;
    always #5 clock = ~clock;

    logic [11:0] mem_aw_id, mem_ar_id, mem_b_id, mem_r_id;
    logic [34:0] mem_aw_addr, mem_ar_addr;
    logic [7:0] mem_aw_len, mem_ar_len;
    logic [2:0] mem_aw_size, mem_ar_size;
    logic [1:0] mem_aw_burst, mem_ar_burst;
    logic mem_aw_valid, mem_aw_ready, mem_w_valid, mem_w_ready, mem_w_last;
    logic [511:0] mem_w_data; logic [63:0] mem_w_strb;
    logic mem_b_valid, mem_b_ready; logic [1:0] mem_b_resp;
    logic mem_ar_valid, mem_ar_ready, mem_r_valid, mem_r_ready, mem_r_last;
    logic [511:0] mem_r_data; logic [1:0] mem_r_resp;
    logic [3:0] mmio_aw_id, mmio_ar_id, mmio_b_id, mmio_r_id;
    logic [34:0] mmio_aw_addr, mmio_ar_addr;
    logic [7:0] mmio_aw_len, mmio_ar_len;
    logic [2:0] mmio_aw_size, mmio_ar_size;
    logic [1:0] mmio_aw_burst, mmio_ar_burst;
    logic mmio_aw_valid, mmio_aw_ready, mmio_w_valid, mmio_w_ready;
    logic [63:0] mmio_w_data; logic [7:0] mmio_w_strb; logic mmio_w_last;
    logic mmio_b_valid, mmio_b_ready, mmio_ar_valid, mmio_ar_ready;
    logic mmio_r_valid, mmio_r_ready, mmio_r_last;
    logic [63:0] mmio_r_data; logic [1:0] mmio_b_resp, mmio_r_resp;
    logic [511:0] memory [0:16383];
    logic write_pending, read_pending, delayed_read;
    logic [34:0] write_addr, read_addr;
    logic [11:0] write_id, read_id;
    integer delay_count, cycles, reset_cycles, drain_quiet_cycles;
    logic reset_requested, reset_asserted, reset_accepted;
    logic delayed_response_inflight_seen;
    logic new_commit_checked;

    function automatic int line_index(input logic [34:0] address);
        line_index = int'((address - BASE) >> 6);
    endfunction
    task automatic put_insn(input int byte_address, input logic [31:0] insn);
        memory[byte_address >> 6][(byte_address & 63) * 8 +: 32] = insn;
    endtask

    initial begin
        cycles = 0;
        delay_count = 0;
        reset_cycles = 0;
        drain_quiet_cycles = 0;
        reset_requested = 1'b0;
        reset_asserted = 1'b0;
        reset_accepted = 1'b0;
        delayed_response_inflight_seen = 1'b0;
        new_commit_checked = 1'b0;
        write_pending = 1'b0;
        read_pending = 1'b0;
        delayed_read = 1'b0;
        mem_b_valid = 1'b0;
        mem_r_valid = 1'b0;
        mmio_b_valid = 1'b0;
        mmio_r_valid = 1'b0;
        for (int i = 0; i < 16384; i++) memory[i] = '0;
        // First boot dirties STORE_ADDR and issues the delayed read.  BASE,
        // STORE_ADDR, DELAYED_ADDR and FLAG_ADDR use non-aliasing cache sets.
        put_insn('h00, 32'h0200_02b7); put_insn('h04, 32'h4022_829b);
        put_insn('h08, 32'h0062_9293); put_insn('h0c, 32'h0044_9337);
        put_insn('h10, 32'h8cd3_031b); put_insn('h14, 32'h00e3_1313);
        put_insn('h18, 32'h4553_0313); put_insn('h1c, 32'h00c3_1313);
        put_insn('h20, 32'h6673_0313); put_insn('h24, 32'h00c3_1313);
        put_insn('h28, 32'h7883_0313); put_insn('h2c, 32'h0062_b023);
        put_insn('h30, 32'h0002_b383); put_insn('h34, 32'h0200_1e37);
        put_insn('h38, 32'h803e_0e1b); put_insn('h3c, 32'h006e_1e13);
        put_insn('h40, 32'h000e_3e83); put_insn('h44, 32'h0000_006f);
        memory[line_index(DELAYED_ADDR)][63:0] = OLD;
        memory[line_index(FLAG_ADDR)][63:0] = 64'b0;
        repeat (8) @(posedge clock); reset = 1'b0;
    end

    assign mem_aw_ready = !write_pending && !mem_b_valid;
    assign mem_w_ready = write_pending;
    assign mem_ar_ready = !read_pending && !mem_r_valid;
    assign mmio_aw_ready = !mmio_b_valid;
    assign mmio_w_ready = mmio_aw_valid;
    assign mmio_ar_ready = !mmio_r_valid;

    always_ff @(posedge clock) begin
        cycles <= cycles + 1;
        if (mem_b_valid && mem_b_ready) mem_b_valid <= 1'b0;
        if (mem_r_valid && mem_r_ready) begin
            if (delayed_read) delayed_response_inflight_seen <= 1'b1;
            mem_r_valid <= 1'b0; read_pending <= 1'b0; delayed_read <= 1'b0;
        end
        if (mem_aw_valid && mem_aw_ready) begin
            write_pending <= 1'b1; write_addr <= mem_aw_addr;
            write_id <= mem_aw_id;
        end
        if (mem_w_valid && mem_w_ready) begin
            for (int b = 0; b < 64; b++)
                if (mem_w_strb[b]) memory[line_index(write_addr)][b*8 +: 8] <=
                    mem_w_data[b*8 +: 8];
            mem_b_valid <= 1'b1; mem_b_id <= write_id;
            mem_b_resp <= 2'b00; write_pending <= 1'b0;
        end
        if (mem_ar_valid && mem_ar_ready) begin
            read_pending <= 1'b1; read_addr <= mem_ar_addr;
            read_id <= mem_ar_id; delayed_read <= (mem_ar_addr == DELAYED_ADDR);
            delay_count <= (mem_ar_addr == DELAYED_ADDR) ? 8 : 1;
        end
        if (read_pending && !mem_r_valid) begin
            if (delay_count > 1) delay_count <= delay_count - 1;
            else begin
                mem_r_valid <= 1'b1; mem_r_id <= read_id;
                mem_r_data <= memory[line_index(read_addr)];
                mem_r_resp <= 2'b00; mem_r_last <= 1'b1;
            end
        end
        if (mmio_b_valid && mmio_b_ready) mmio_b_valid <= 1'b0;
        if (mmio_aw_valid && mmio_w_valid && mmio_aw_ready) begin
            mmio_b_valid <= 1'b1; mmio_b_id <= mmio_aw_id;
            mmio_b_resp <= 2'b00;
        end
        if (mmio_r_valid && mmio_r_ready) mmio_r_valid <= 1'b0;
        if (mmio_ar_valid && mmio_ar_ready) begin
            mmio_r_valid <= 1'b1; mmio_r_id <= mmio_ar_id;
            mmio_r_data <= 64'b0; mmio_r_resp <= 2'b00; mmio_r_last <= 1'b1;
        end
        if (!reset_requested && delayed_response_inflight_seen &&
            dut.tile_prci_domain.element_reset_domain_rockettile.dcache
                .u_cxltee_dcache_reset_monitor.dirty_old_seen) begin
            reset_requested <= 1'b1;
            drain_quiet_cycles <= 0;
        end else if (reset_requested && !reset_asserted) begin
            if (!dut.tile_prci_domain.element_reset_domain_rockettile.dcache
                    .auto_out_c_valid &&
                !dut.coh_wrapper.l2.auto_out_c_valid &&
                !mem_aw_valid && !mem_w_valid && !write_pending &&
                !read_pending && !mem_r_valid && !mem_b_valid) begin
                // The security boundary accepts reset only after protocol
                // obligations retire.  For this real-collateral directed
                // proof, require a sustained quiet window long enough for
                // already-issued inclusive-cache pipeline work to become
                // externally visible and drain as well.
                if (drain_quiet_cycles == 63) begin
                    // Drive the synchronous generated reset now.  Acceptance
                    // is recorded on the following edge, after the real
                    // generated cache state has sampled this assertion.
                    reset_asserted <= 1'b1;
                    reset <= 1'b1;
                    reset_cycles <= 0;
                end else begin
                    drain_quiet_cycles <= drain_quiet_cycles + 1;
                end
            end else begin
                drain_quiet_cycles <= 0;
            end
        end else if (reset_asserted && !reset_accepted) begin
            // The top-level input is synchronously distributed through the
            // generated PRCI domains.  Record acceptance only after monitors
            // on the real D/I/inclusive-cache instances have observed their
            // local reset, rather than assuming a one-cycle propagation.
            if (dut.tile_prci_domain.element_reset_domain_rockettile.dcache
                    .u_cxltee_dcache_reset_monitor.local_reset_seen &&
                dut.tile_prci_domain.element_reset_domain_rockettile.frontend
                    .icache.u_cxltee_icache_reset_monitor.local_reset_seen &&
                dut.coh_wrapper.l2.u_cxltee_inclusive_reset_monitor.reset_seen) begin
                $display("CXLTEE_CACHE_RESET_ACCEPTED time=%0t cycle=%0d",
                         $time, cycles);
                reset_accepted <= 1'b1;
            end
        end else if (reset_accepted && reset) begin
            reset_cycles <= reset_cycles + 1;
            if (reset_cycles == 8) begin
                memory[line_index(DELAYED_ADDR)][63:0] <= NEW;
                // Replace the cached first-boot instruction sentinel with a
                // minimal recovery program: construct DELAYED_ADDR in x30,
                // load NEW into x10, then loop without a reporting store.
                memory[line_index(BASE)][31:0] <= 32'h0200_1f37;
                memory[line_index(BASE)][63:32] <= 32'h803f_0f1b;
                memory[line_index(BASE)][95:64] <= 32'h006f_1f13;
                memory[line_index(BASE)][127:96] <= 32'h000f_3503;
                memory[line_index(BASE)][159:128] <= 32'h0000_006f;
                reset <= 1'b0;
            end
        end
        if (new_commit_checked) begin
            if (dut.tile_prci_domain.element_reset_domain_rockettile.core
                    .u_cxltee_rocket_commit_monitor.restarted_old_seen)
                $fatal(1, "OLD data reappeared after restart");
            if (!dut.tile_prci_domain.element_reset_domain_rockettile.frontend
                    .icache.u_cxltee_icache_reset_monitor.clear_seen)
                $fatal(1, "ICache valid/refill state did not clear");
            if (!dut.tile_prci_domain.element_reset_domain_rockettile.dcache
                    .u_cxltee_dcache_reset_monitor.resetting_finished)
                $fatal(1, "DCache metadata reset sweep did not finish");
            if (dut.tile_prci_domain.element_reset_domain_rockettile.core
                    .u_cxltee_rocket_commit_monitor.reporting_store_seen)
                $fatal(1, "recovery program used a reporting store");
            if (!dut.tile_prci_domain.element_reset_domain_rockettile.core
                    .u_cxltee_rocket_commit_monitor.recovery_instruction_seen)
                $fatal(1, "changed recovery instruction did not commit");
            if (!dut.coh_wrapper.l2.inclusive_cache_bank_sched.directory
                    .u_cxltee_directory_reset_monitor.wipe_complete)
                $fatal(1, "inclusive Directory wipe did not complete");
            $display("CXLTEE_GENERATED_DIGITALTOP_CACHE_RESET_EXERCISED_SCENARIOS=PASS");
            $finish;
        end
        if (cycles > 120000)
            $fatal(1, "cache reset scenario timed out dirty=%0b delayed=%0b",
                dut.tile_prci_domain.element_reset_domain_rockettile.dcache
                    .u_cxltee_dcache_reset_monitor.dirty_old_seen,
                delayed_response_inflight_seen);
    end

    // Sample after generated sequential reset effects settle.  This avoids
    // mistaking the pre-NBA C value on the synchronous-reset sampling edge
    // for a post-acceptance transaction, while still checking every accepted
    // reset/restart cycle.
    always @(posedge clock) begin
        #1;
        if (reset_accepted) begin
            if (dut.tile_prci_domain.element_reset_domain_rockettile.dcache
                    .auto_out_c_valid)
                $fatal(1, "DCache Release after local-reset acceptance");
            if (dut.coh_wrapper.l2.auto_out_c_valid)
                $fatal(1,
                    "InclusiveCache C after acceptance opcode=%0d param=%0d addr=%h dir_ready=%0b",
                    dut.coh_wrapper.l2.auto_out_c_bits_opcode,
                    dut.coh_wrapper.l2.auto_out_c_bits_param,
                    dut.coh_wrapper.l2.auto_out_c_bits_address,
                    dut.coh_wrapper.l2.inclusive_cache_bank_sched.directory.io_ready);
            if (mem_aw_valid && mem_aw_ready)
                $fatal(1, "external DigitalTop AXI AW after reset acceptance");
            if (mem_w_valid && mem_w_ready)
                $fatal(1, "external DigitalTop AXI W after reset acceptance");
            if (dut.tile_prci_domain.element_reset_domain_rockettile.core
                    .u_cxltee_rocket_commit_monitor.restarted_new_seen)
                new_commit_checked = 1'b1;
        end
    end

    DigitalTop dut (
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock(clock),
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset(reset),
        .resetctrl_hartIsInReset_0(1'b0), .debug_clock(clock), .debug_reset(reset),
        .debug_systemjtag_jtag_TCK(1'b0), .debug_systemjtag_jtag_TMS(1'b0),
        .debug_systemjtag_jtag_TDI(1'b0), .debug_systemjtag_reset(reset),
        .debug_dmactiveAck(1'b0),
        .mem_axi4_0_aw_ready(mem_aw_ready), .mem_axi4_0_aw_valid(mem_aw_valid),
        .mem_axi4_0_aw_bits_id(mem_aw_id), .mem_axi4_0_aw_bits_addr(mem_aw_addr),
        .mem_axi4_0_aw_bits_len(mem_aw_len), .mem_axi4_0_aw_bits_size(mem_aw_size),
        .mem_axi4_0_aw_bits_burst(mem_aw_burst), .mem_axi4_0_w_ready(mem_w_ready),
        .mem_axi4_0_w_valid(mem_w_valid), .mem_axi4_0_w_bits_data(mem_w_data),
        .mem_axi4_0_w_bits_strb(mem_w_strb), .mem_axi4_0_w_bits_last(mem_w_last),
        .mem_axi4_0_b_ready(mem_b_ready), .mem_axi4_0_b_valid(mem_b_valid),
        .mem_axi4_0_b_bits_id(mem_b_id), .mem_axi4_0_b_bits_resp(mem_b_resp),
        .mem_axi4_0_ar_ready(mem_ar_ready), .mem_axi4_0_ar_valid(mem_ar_valid),
        .mem_axi4_0_ar_bits_id(mem_ar_id), .mem_axi4_0_ar_bits_addr(mem_ar_addr),
        .mem_axi4_0_ar_bits_len(mem_ar_len), .mem_axi4_0_ar_bits_size(mem_ar_size),
        .mem_axi4_0_ar_bits_burst(mem_ar_burst), .mem_axi4_0_r_ready(mem_r_ready),
        .mem_axi4_0_r_valid(mem_r_valid), .mem_axi4_0_r_bits_id(mem_r_id),
        .mem_axi4_0_r_bits_data(mem_r_data), .mem_axi4_0_r_bits_resp(mem_r_resp),
        .mem_axi4_0_r_bits_last(mem_r_last),
        .mmio_axi4_0_aw_ready(mmio_aw_ready), .mmio_axi4_0_aw_valid(mmio_aw_valid),
        .mmio_axi4_0_aw_bits_id(mmio_aw_id), .mmio_axi4_0_aw_bits_addr(mmio_aw_addr),
        .mmio_axi4_0_aw_bits_len(mmio_aw_len), .mmio_axi4_0_aw_bits_size(mmio_aw_size),
        .mmio_axi4_0_aw_bits_burst(mmio_aw_burst), .mmio_axi4_0_w_ready(mmio_w_ready),
        .mmio_axi4_0_w_valid(mmio_w_valid), .mmio_axi4_0_w_bits_data(mmio_w_data),
        .mmio_axi4_0_w_bits_strb(mmio_w_strb), .mmio_axi4_0_w_bits_last(mmio_w_last),
        .mmio_axi4_0_b_ready(mmio_b_ready), .mmio_axi4_0_b_valid(mmio_b_valid),
        .mmio_axi4_0_b_bits_id(mmio_b_id), .mmio_axi4_0_b_bits_resp(mmio_b_resp),
        .mmio_axi4_0_ar_ready(mmio_ar_ready), .mmio_axi4_0_ar_valid(mmio_ar_valid),
        .mmio_axi4_0_ar_bits_id(mmio_ar_id), .mmio_axi4_0_ar_bits_addr(mmio_ar_addr),
        .mmio_axi4_0_ar_bits_len(mmio_ar_len), .mmio_axi4_0_ar_bits_size(mmio_ar_size),
        .mmio_axi4_0_ar_bits_burst(mmio_ar_burst), .mmio_axi4_0_r_ready(mmio_r_ready),
        .mmio_axi4_0_r_valid(mmio_r_valid), .mmio_axi4_0_r_bits_id(mmio_r_id),
        .mmio_axi4_0_r_bits_data(mmio_r_data), .mmio_axi4_0_r_bits_resp(mmio_r_resp),
        .mmio_axi4_0_r_bits_last(mmio_r_last), .custom_boot(1'b1),
        .serial_tl_0_in_valid(1'b0), .serial_tl_0_in_bits_phit('0),
        .serial_tl_0_out_ready(1'b1), .serial_tl_0_clock_in(clock),
        .uart_0_rxd(1'b1)
    );
endmodule
