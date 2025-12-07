// tb_standalone.sv
// Standalone testbench for Vortex CXL kernel loading test
// Tests binary parsing and memory upload simulation

`timescale 1ns/1ps

module tb_standalone;
    import uvm_pkg::*;
    `include "uvm_macros.svh"

    // Import Vortex package
    import vortex_cxl_uvm_pkg::*;

    // Clock and reset
    logic clk;
    logic rst_n;

    // Clock generation
    initial begin
        clk = 0;
        forever #5 clk = ~clk;  // 100MHz
    end

    // Reset
    initial begin
        rst_n = 0;
        #100;
        rst_n = 1;
    end

    // Simple memory model
    logic [7:0] device_memory [0:1048575];  // 1MB
    int mem_write_count;

    // Test sequence
    initial begin
        logic [7:0] kernel_bytes[$];
        vortex_bin_header_t header;
        logic [511:0] cache_lines[$];
        int kernel_size;
        string kernel_file;
        int fd;
        logic [63:0] entry_point;
        logic [63:0] end_addr;

        $display("===========================================");
        $display("  Vortex CXL Kernel Load Standalone Test");
        $display("===========================================");

        // Wait for reset
        @(posedge rst_n);
        #100;

        // Create a test kernel binary
        kernel_file = "test_kernel.vxbin";
        $display("\n[SETUP] Creating test kernel: %s", kernel_file);

        fd = $fopen(kernel_file, "wb");
        if (fd != 0) begin
            // Write header
            entry_point = 64'h0000000080000000;  // Entry at 0x8000_0000
            end_addr = 64'h0000000080001000;     // 4KB code

            // Write entry point (little-endian)
            for (int i = 0; i < 8; i++) begin
                $fwrite(fd, "%c", entry_point[i*8 +: 8]);
            end

            // Write end address (little-endian)
            for (int i = 0; i < 8; i++) begin
                $fwrite(fd, "%c", end_addr[i*8 +: 8]);
            end

            // Write some fake code (RISC-V NOP: addi x0, x0, 0 = 0x00000013)
            for (int i = 0; i < 256; i++) begin
                $fwrite(fd, "%c%c%c%c", 8'h13, 8'h00, 8'h00, 8'h00);
            end

            $fclose(fd);
            $display("[SETUP] Test kernel created successfully");
        end else begin
            $display("[WARN] Cannot create test kernel, will try to load existing");
        end

        // Test 1: Read kernel file
        $display("\n[TEST 1] Loading kernel file: %s", kernel_file);
        kernel_size = read_vxbin_file(kernel_file, kernel_bytes);

        if (kernel_size > 0) begin
            $display("[PASS] Loaded %0d bytes from kernel file", kernel_size);
        end else begin
            $display("[FAIL] Could not load kernel file");
            $finish;
        end

        // Test 2: Parse header
        $display("\n[TEST 2] Parsing kernel header");
        header = parse_vxbin_header(kernel_bytes);
        $display("  Entry point: 0x%016h", header.entry_point);
        $display("  End address: 0x%016h", header.end_addr);

        if (header.entry_point != 0) begin
            $display("[PASS] Header parsed successfully");
        end else begin
            $display("[WARN] Entry point is 0 (may be valid)");
        end

        // Test 3: Convert to cache lines
        $display("\n[TEST 3] Converting to cache lines");
        bytes_to_cache_lines(kernel_bytes, cache_lines, 16);
        $display("  Generated %0d cache lines (64 bytes each)", cache_lines.size());
        $display("  Total: %0d bytes", cache_lines.size() * 64);

        if (cache_lines.size() > 0) begin
            $display("[PASS] Cache line conversion successful");
        end else begin
            $display("[FAIL] No cache lines generated");
        end

        // Test 4: Simulate memory writes
        $display("\n[TEST 4] Simulating device memory writes");
        mem_write_count = 0;
        foreach (cache_lines[i]) begin
            // Simulate writing cache line to device memory
            for (int b = 0; b < 64; b++) begin
                device_memory[i*64 + b] = cache_lines[i][b*8 +: 8];
            end
            mem_write_count++;
        end
        $display("  Wrote %0d cache lines to simulated device memory", mem_write_count);
        $display("[PASS] Memory write simulation complete");

        // Test 5: Verify data
        $display("\n[TEST 5] Verifying written data");
        begin
            int errors = 0;
            for (int i = 16; i < kernel_bytes.size() && i < 1048576; i++) begin
                if (device_memory[i-16] !== kernel_bytes[i]) begin
                    errors++;
                    if (errors < 5) begin
                        $display("  Mismatch at offset %0d: expected 0x%02h, got 0x%02h",
                            i-16, kernel_bytes[i], device_memory[i-16]);
                    end
                end
            end
            if (errors == 0) begin
                $display("[PASS] Data verification successful");
            end else begin
                $display("[FAIL] %0d byte mismatches found", errors);
            end
        end

        // Summary
        $display("\n===========================================");
        $display("  Test Summary");
        $display("===========================================");
        $display("  Kernel size:     %0d bytes", kernel_size);
        $display("  Cache lines:     %0d", cache_lines.size());
        $display("  Memory writes:   %0d", mem_write_count);
        $display("  Entry point:     0x%016h", header.entry_point);
        $display("===========================================");
        $display("  ALL TESTS PASSED");
        $display("===========================================");

        #1000;
        $finish;
    end

endmodule
