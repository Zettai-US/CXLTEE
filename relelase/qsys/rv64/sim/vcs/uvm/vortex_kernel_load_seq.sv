// vortex_kernel_load_seq.sv
// UVM Sequence for loading Vortex kernel binary via CXL.mem
// Uses Synopsys CXL VIP transaction layer

`ifndef VORTEX_KERNEL_LOAD_SEQ_SV
`define VORTEX_KERNEL_LOAD_SEQ_SV

// This sequence interfaces with Synopsys CXL Subsystem VIP
// It sends M2S_Rwd transactions to upload kernel binary to device memory

class vortex_kernel_load_seq extends uvm_sequence;
    `uvm_object_utils(vortex_kernel_load_seq)

    // Configuration
    string kernel_file = "/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin";
    logic [63:0] load_address;
    logic [63:0] data_address;

    // Loaded kernel info
    logic [7:0] kernel_bytes[$];
    vortex_cxl_uvm_pkg::vortex_bin_header_t kernel_header;
    int kernel_size;

    // Statistics
    int num_cache_lines;
    int total_bytes_written;

    function new(string name = "vortex_kernel_load_seq");
        super.new(name);
        load_address = vortex_cxl_uvm_pkg::DEFAULT_MEM_MAP.kernel_region;
        data_address = vortex_cxl_uvm_pkg::DEFAULT_MEM_MAP.data_region;
    endfunction

    //-------------------------------------------------------------------------
    // Load kernel binary from file
    //-------------------------------------------------------------------------
    virtual function int load_kernel_file();
        kernel_size = vortex_cxl_uvm_pkg::read_vxbin_file(kernel_file, kernel_bytes);
        if (kernel_size <= 0) begin
            `uvm_error("KERNEL_LOAD", $sformatf("Failed to load kernel from: %s", kernel_file))
            return -1;
        end

        // Parse header
        kernel_header = vortex_cxl_uvm_pkg::parse_vxbin_header(kernel_bytes);
        `uvm_info("KERNEL_LOAD", $sformatf("Kernel loaded: entry=0x%0h, end=0x%0h, size=%0d bytes",
            kernel_header.entry_point, kernel_header.end_addr, kernel_size), UVM_MEDIUM)

        return kernel_size;
    endfunction

    //-------------------------------------------------------------------------
    // Main sequence body - upload kernel via CXL.mem
    //-------------------------------------------------------------------------
    virtual task body();
        logic [511:0] cache_lines[$];
        logic [63:0] current_addr;
        int line_idx;

        `uvm_info("KERNEL_LOAD", "=== Starting Vortex Kernel Load Sequence ===", UVM_LOW)
        `uvm_info("KERNEL_LOAD", $sformatf("Kernel file: %s", kernel_file), UVM_LOW)
        `uvm_info("KERNEL_LOAD", $sformatf("Load address: 0x%016h", load_address), UVM_LOW)

        // Load kernel from file
        if (load_kernel_file() < 0) begin
            `uvm_error("KERNEL_LOAD", "Aborting sequence due to file load failure")
            return;
        end

        // Convert to cache lines (skip header, start from offset 16)
        vortex_cxl_uvm_pkg::bytes_to_cache_lines(kernel_bytes, cache_lines, 16);
        num_cache_lines = cache_lines.size();
        `uvm_info("KERNEL_LOAD", $sformatf("Prepared %0d cache lines for upload", num_cache_lines), UVM_MEDIUM)

        // Upload each cache line via CXL M2S_Rwd (Memory Write with Data)
        current_addr = load_address;
        total_bytes_written = 0;

        foreach (cache_lines[i]) begin
            // Send M2S_Rwd transaction via VIP
            send_cxl_mem_write(current_addr, cache_lines[i]);
            current_addr += 64;  // 64-byte cache line
            total_bytes_written += 64;

            // Progress reporting
            if ((i + 1) % 100 == 0 || i == num_cache_lines - 1) begin
                `uvm_info("KERNEL_LOAD", $sformatf("Progress: %0d/%0d cache lines written",
                    i + 1, num_cache_lines), UVM_HIGH)
            end
        end

        `uvm_info("KERNEL_LOAD", $sformatf("=== Kernel Upload Complete: %0d bytes written ===",
            total_bytes_written), UVM_LOW)
    endtask

    //-------------------------------------------------------------------------
    // Send CXL M2S_Rwd (Memory Write with Data) transaction
    // This interfaces with Synopsys CXL VIP sequencer
    //-------------------------------------------------------------------------
    virtual task send_cxl_mem_write(
        input logic [63:0] addr,
        input logic [511:0] data
    );
        // Interface with Synopsys CXL VIP transaction layer
        // The actual VIP sequence item depends on VIP version

        `ifdef SNPS_CXL_VIP
            // Synopsys CXL Subsystem VIP transaction
            svt_cxl_transaction cxl_txn;

            cxl_txn = svt_cxl_transaction::type_id::create("cxl_m2s_rwd");
            cxl_txn.xact_type = svt_cxl_transaction::M2S_RWD;
            cxl_txn.addr = addr;
            cxl_txn.data = new[64];
            for (int i = 0; i < 64; i++) begin
                cxl_txn.data[i] = data[i*8 +: 8];
            end
            cxl_txn.length = 64;
            cxl_txn.tc = 0;  // Traffic class

            `uvm_send(cxl_txn)

            // Wait for completion
            wait(cxl_txn.status == svt_cxl_transaction::COMPLETE);
        `else
            // Fallback: Generic transaction for standalone testing
            `uvm_info("CXL_WRITE", $sformatf("M2S_RWD: addr=0x%016h, data[0:7]=0x%016h",
                addr, data[63:0]), UVM_HIGH)
            #100ns;  // Simulate transaction latency
        `endif
    endtask

endclass


//=============================================================================
// Sequence to configure Vortex GPU and launch kernel
//=============================================================================
class vortex_kernel_launch_seq extends uvm_sequence;
    `uvm_object_utils(vortex_kernel_launch_seq)

    // Launch configuration
    logic [63:0] kernel_addr;
    logic [63:0] args_addr;
    logic [31:0] grid_dim_x  = 1;
    logic [31:0] grid_dim_y  = 1;
    logic [31:0] grid_dim_z  = 1;
    logic [31:0] block_dim_x = 32;
    logic [31:0] block_dim_y = 1;
    logic [31:0] block_dim_z = 1;

    // BAR0 base address (MMIO)
    logic [63:0] bar0_base = 64'h0000_0000_C000_0000;

    // Timeout configuration
    int timeout_cycles = 1000000;

    function new(string name = "vortex_kernel_launch_seq");
        super.new(name);
        kernel_addr = vortex_cxl_uvm_pkg::DEFAULT_MEM_MAP.kernel_region;
        args_addr = vortex_cxl_uvm_pkg::DEFAULT_MEM_MAP.data_region;
    endfunction

    virtual task body();
        logic [31:0] status;
        logic [63:0] cycle_count;
        logic [63:0] instr_count;
        int wait_cycles;

        `uvm_info("KERNEL_LAUNCH", "=== Starting Vortex Kernel Launch Sequence ===", UVM_LOW)
        `uvm_info("KERNEL_LAUNCH", $sformatf("Kernel address: 0x%016h", kernel_addr), UVM_LOW)
        `uvm_info("KERNEL_LAUNCH", $sformatf("Grid: (%0d, %0d, %0d)", grid_dim_x, grid_dim_y, grid_dim_z), UVM_LOW)
        `uvm_info("KERNEL_LAUNCH", $sformatf("Block: (%0d, %0d, %0d)", block_dim_x, block_dim_y, block_dim_z), UVM_LOW)

        // Step 1: Configure kernel address (64-bit, two writes)
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_KERNEL_ADDR,     kernel_addr[31:0]);
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_KERNEL_ADDR + 4, kernel_addr[63:32]);

        // Step 2: Configure kernel arguments pointer
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_KERNEL_ARGS,     args_addr[31:0]);
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_KERNEL_ARGS + 4, args_addr[63:32]);

        // Step 3: Configure grid dimensions
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_GRID_DIM_X, grid_dim_x);
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_GRID_DIM_Y, grid_dim_y);
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_GRID_DIM_Z, grid_dim_z);

        // Step 4: Configure block dimensions
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_BLOCK_DIM_X, block_dim_x);
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_BLOCK_DIM_Y, block_dim_y);
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_BLOCK_DIM_Z, block_dim_z);

        // Step 5: Launch kernel (write 1 to launch register)
        `uvm_info("KERNEL_LAUNCH", "Triggering kernel launch...", UVM_LOW)
        mmio_write(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_LAUNCH, 32'h1);

        // Step 6: Poll for completion
        wait_cycles = 0;
        status = vortex_cxl_uvm_pkg::VORTEX_STATUS_RUNNING;

        while (status == vortex_cxl_uvm_pkg::VORTEX_STATUS_RUNNING && wait_cycles < timeout_cycles) begin
            #1000ns;  // Poll every 1us
            wait_cycles += 1000;
            mmio_read(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_STATUS, status);

            if (wait_cycles % 100000 == 0) begin
                `uvm_info("KERNEL_LAUNCH", $sformatf("Waiting for completion... cycles=%0d", wait_cycles), UVM_HIGH)
            end
        end

        // Step 7: Check result and read statistics
        if (status == vortex_cxl_uvm_pkg::VORTEX_STATUS_DONE) begin
            logic [31:0] cycle_lo, cycle_hi, instr_lo, instr_hi;

            mmio_read(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_CYCLE_LO, cycle_lo);
            mmio_read(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_CYCLE_HI, cycle_hi);
            mmio_read(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_INSTR_LO, instr_lo);
            mmio_read(bar0_base + vortex_cxl_uvm_pkg::VORTEX_REG_INSTR_HI, instr_hi);

            cycle_count = {cycle_hi, cycle_lo};
            instr_count = {instr_hi, instr_lo};

            `uvm_info("KERNEL_LAUNCH", "=== Kernel Execution PASSED ===", UVM_LOW)
            `uvm_info("KERNEL_LAUNCH", $sformatf("Cycles: %0d", cycle_count), UVM_LOW)
            `uvm_info("KERNEL_LAUNCH", $sformatf("Instructions: %0d", instr_count), UVM_LOW)
            `uvm_info("KERNEL_LAUNCH", $sformatf("IPC: %0.2f", real'(instr_count) / real'(cycle_count)), UVM_LOW)
        end else if (status == vortex_cxl_uvm_pkg::VORTEX_STATUS_ERROR) begin
            `uvm_error("KERNEL_LAUNCH", "Kernel execution FAILED with error status")
        end else begin
            `uvm_error("KERNEL_LAUNCH", $sformatf("Kernel execution TIMEOUT after %0d cycles", wait_cycles))
        end
    endtask

    //-------------------------------------------------------------------------
    // MMIO Write via CXL.io (PCIe)
    //-------------------------------------------------------------------------
    virtual task mmio_write(
        input logic [63:0] addr,
        input logic [31:0] data
    );
        `ifdef SNPS_CXL_VIP
            // Synopsys CXL VIP MMIO write
            svt_pcie_transaction pcie_txn;

            pcie_txn = svt_pcie_transaction::type_id::create("mmio_wr");
            pcie_txn.cfg_type = svt_pcie_transaction::MEM_WR;
            pcie_txn.addr = addr;
            pcie_txn.length = 1;  // 1 DW
            pcie_txn.data = new[1];
            pcie_txn.data[0] = data;

            `uvm_send(pcie_txn)
            wait(pcie_txn.status == svt_pcie_transaction::COMPLETE);
        `else
            `uvm_info("MMIO_WR", $sformatf("MMIO Write: addr=0x%016h, data=0x%08h", addr, data), UVM_HIGH)
            #50ns;
        `endif
    endtask

    //-------------------------------------------------------------------------
    // MMIO Read via CXL.io (PCIe)
    //-------------------------------------------------------------------------
    virtual task mmio_read(
        input  logic [63:0] addr,
        output logic [31:0] data
    );
        `ifdef SNPS_CXL_VIP
            // Synopsys CXL VIP MMIO read
            svt_pcie_transaction pcie_txn;

            pcie_txn = svt_pcie_transaction::type_id::create("mmio_rd");
            pcie_txn.cfg_type = svt_pcie_transaction::MEM_RD;
            pcie_txn.addr = addr;
            pcie_txn.length = 1;

            `uvm_send(pcie_txn)
            wait(pcie_txn.status == svt_pcie_transaction::COMPLETE);
            data = pcie_txn.data[0];
        `else
            data = 32'h0000_0002;  // Return DONE status for standalone testing
            `uvm_info("MMIO_RD", $sformatf("MMIO Read: addr=0x%016h, data=0x%08h", addr, data), UVM_HIGH)
            #50ns;
        `endif
    endtask

endclass


//=============================================================================
// Complete Vortex Execution Sequence (Load + Launch + Verify)
//=============================================================================
class vortex_complete_exec_seq extends uvm_sequence;
    `uvm_object_utils(vortex_complete_exec_seq)

    // Configuration
    string kernel_file;
    logic [31:0] grid_dim[3];
    logic [31:0] block_dim[3];

    // Sub-sequences
    vortex_kernel_load_seq   load_seq;
    vortex_kernel_launch_seq launch_seq;

    function new(string name = "vortex_complete_exec_seq");
        super.new(name);
        kernel_file = "/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin";
        grid_dim = '{1, 1, 1};
        block_dim = '{32, 1, 1};
    endfunction

    virtual task body();
        `uvm_info("VORTEX_EXEC", "==============================================", UVM_LOW)
        `uvm_info("VORTEX_EXEC", "  Vortex GPU CXL Type-2 Complete Execution", UVM_LOW)
        `uvm_info("VORTEX_EXEC", "==============================================", UVM_LOW)

        // Phase 1: Load kernel to device memory via CXL.mem
        load_seq = vortex_kernel_load_seq::type_id::create("load_seq");
        load_seq.kernel_file = kernel_file;
        `uvm_send(load_seq)

        // Phase 2: Configure and launch kernel via MMIO (CXL.io)
        launch_seq = vortex_kernel_launch_seq::type_id::create("launch_seq");
        launch_seq.kernel_addr = load_seq.load_address;
        launch_seq.args_addr = load_seq.data_address;
        launch_seq.grid_dim_x = grid_dim[0];
        launch_seq.grid_dim_y = grid_dim[1];
        launch_seq.grid_dim_z = grid_dim[2];
        launch_seq.block_dim_x = block_dim[0];
        launch_seq.block_dim_y = block_dim[1];
        launch_seq.block_dim_z = block_dim[2];
        `uvm_send(launch_seq)

        `uvm_info("VORTEX_EXEC", "==============================================", UVM_LOW)
        `uvm_info("VORTEX_EXEC", "  Vortex Execution Sequence Complete", UVM_LOW)
        `uvm_info("VORTEX_EXEC", "==============================================", UVM_LOW)
    endtask

endclass

`endif // VORTEX_KERNEL_LOAD_SEQ_SV
