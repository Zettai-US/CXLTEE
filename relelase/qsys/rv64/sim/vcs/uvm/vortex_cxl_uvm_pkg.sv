// vortex_cxl_uvm_pkg.sv
// UVM Package for Vortex GPU + CXL Type-2 Verification
// Defines common types, base classes, and utilities for CXL VIP tests

`ifndef VORTEX_CXL_UVM_PKG_SV
`define VORTEX_CXL_UVM_PKG_SV

package vortex_cxl_uvm_pkg;
    import uvm_pkg::*;
    `include "uvm_macros.svh"

    //=========================================================================
    // Vortex GPU Register Map (CSR offsets)
    //=========================================================================
    typedef enum logic [11:0] {
        // Status and Control
        VORTEX_CSR_MSTATUS      = 12'h000,  // GPU Status
        VORTEX_CSR_MTVEC        = 12'h004,  // Trap vector
        VORTEX_CSR_MHARTID      = 12'h008,  // Hardware thread ID
        VORTEX_CSR_MGPUID       = 12'h00C,  // GPU ID

        // Kernel Launch Registers (BAR0)
        VORTEX_REG_KERNEL_ADDR  = 12'h100,  // Kernel code address (64-bit)
        VORTEX_REG_KERNEL_ARGS  = 12'h108,  // Kernel arguments pointer
        VORTEX_REG_GRID_DIM_X   = 12'h110,  // Grid dimension X
        VORTEX_REG_GRID_DIM_Y   = 12'h114,  // Grid dimension Y
        VORTEX_REG_GRID_DIM_Z   = 12'h118,  // Grid dimension Z
        VORTEX_REG_BLOCK_DIM_X  = 12'h11C,  // Block dimension X
        VORTEX_REG_BLOCK_DIM_Y  = 12'h120,  // Block dimension Y
        VORTEX_REG_BLOCK_DIM_Z  = 12'h124,  // Block dimension Z
        VORTEX_REG_LAUNCH       = 12'h128,  // Kernel launch trigger (write 1)
        VORTEX_REG_STATUS       = 12'h12C,  // Execution status
        VORTEX_REG_CYCLE_LO     = 12'h130,  // Cycle count low
        VORTEX_REG_CYCLE_HI     = 12'h134,  // Cycle count high
        VORTEX_REG_INSTR_LO     = 12'h138,  // Instruction count low
        VORTEX_REG_INSTR_HI     = 12'h13C   // Instruction count high
    } vortex_csr_e;

    // Vortex kernel status values
    typedef enum logic [7:0] {
        VORTEX_STATUS_IDLE      = 8'h00,
        VORTEX_STATUS_RUNNING   = 8'h01,
        VORTEX_STATUS_DONE      = 8'h02,
        VORTEX_STATUS_ERROR     = 8'hFF
    } vortex_status_e;

    //=========================================================================
    // CXL Memory Address Map
    //=========================================================================
    typedef struct packed {
        logic [63:0] hdm_base;        // Host-managed Device Memory base
        logic [63:0] hdm_size;        // HDM size
        logic [63:0] kernel_region;   // Kernel code region
        logic [63:0] data_region;     // Data region
        logic [63:0] stack_region;    // Stack region
        logic [63:0] heap_region;     // Heap region
    } cxl_mem_map_t;

    // Default memory map for Vortex CXL device
    localparam cxl_mem_map_t DEFAULT_MEM_MAP = '{
        hdm_base:       64'h0000_0000_8000_0000,  // 2GB offset
        hdm_size:       64'h0000_0000_4000_0000,  // 1GB HDM
        kernel_region:  64'h0000_0000_8000_0000,  // Kernel at HDM base
        data_region:    64'h0000_0000_9000_0000,  // Data at +256MB
        stack_region:   64'h0000_0000_A000_0000,  // Stack at +512MB
        heap_region:    64'h0000_0000_B000_0000   // Heap at +768MB
    };

    //=========================================================================
    // Vortex Binary Header (from .vxbin format)
    //=========================================================================
    typedef struct packed {
        logic [63:0] entry_point;     // Program entry point
        logic [63:0] end_addr;        // Program end address
    } vortex_bin_header_t;

    //=========================================================================
    // Kernel Launch Configuration
    //=========================================================================
    typedef struct {
        string       kernel_path;     // Path to .vxbin file
        logic [31:0] grid_dim[3];     // Grid dimensions (x,y,z)
        logic [31:0] block_dim[3];    // Block dimensions (x,y,z)
        logic [63:0] args_ptr;        // Pointer to kernel arguments
        int          timeout_cycles;  // Execution timeout
    } kernel_config_t;

    //=========================================================================
    // CXL Transaction Types (for scoreboard)
    //=========================================================================
    typedef enum {
        CXL_TXN_M2S_REQ,      // Memory read request
        CXL_TXN_M2S_RWD,      // Memory write with data
        CXL_TXN_S2M_NDR,      // No-data response
        CXL_TXN_S2M_DRS,      // Data response
        CXL_TXN_CACHE_REQ,    // Cache request
        CXL_TXN_CACHE_RSP     // Cache response
    } cxl_txn_type_e;

    typedef struct {
        cxl_txn_type_e txn_type;
        logic [63:0]   address;
        logic [511:0]  data;         // 64-byte cache line
        logic [15:0]   tag;
        int            latency_ns;
    } cxl_txn_record_t;

    //=========================================================================
    // Utility Functions
    //=========================================================================

    // Read Vortex binary file and return byte array
    function automatic int read_vxbin_file(
        input  string       filename,
        output logic [7:0]  data[$]
    );
        int fd;
        int byte_val;

        fd = $fopen(filename, "rb");
        if (fd == 0) begin
            `uvm_error("VORTEX_PKG", $sformatf("Failed to open file: %s", filename))
            return -1;
        end

        data = {};
        while (!$feof(fd)) begin
            byte_val = $fgetc(fd);
            if (byte_val >= 0) begin
                data.push_back(byte_val[7:0]);
            end
        end

        $fclose(fd);
        `uvm_info("VORTEX_PKG", $sformatf("Loaded %0d bytes from %s", data.size(), filename), UVM_MEDIUM)
        return data.size();
    endfunction

    // Parse Vortex binary header
    function automatic vortex_bin_header_t parse_vxbin_header(
        input logic [7:0] data[$]
    );
        vortex_bin_header_t hdr;
        int i;

        if (data.size() < 16) begin
            hdr.entry_point = '0;
            hdr.end_addr = '0;
            return hdr;
        end

        // Little-endian: entry point (8 bytes)
        hdr.entry_point = '0;
        for (i = 0; i < 8; i++) begin
            hdr.entry_point[i*8 +: 8] = data[i];
        end

        // Little-endian: end address (8 bytes)
        hdr.end_addr = '0;
        for (i = 0; i < 8; i++) begin
            hdr.end_addr[i*8 +: 8] = data[8 + i];
        end

        return hdr;
    endfunction

    // Convert byte array to 64-byte cache lines
    function automatic void bytes_to_cache_lines(
        input  logic [7:0]   bytes[$],
        output logic [511:0] lines[$],
        input  int           offset = 0
    );
        int num_lines;
        int byte_idx;
        logic [511:0] line;

        lines = {};
        num_lines = (bytes.size() - offset + 63) / 64;

        for (int l = 0; l < num_lines; l++) begin
            line = '0;
            for (int b = 0; b < 64; b++) begin
                byte_idx = offset + l * 64 + b;
                if (byte_idx < bytes.size()) begin
                    line[b*8 +: 8] = bytes[byte_idx];
                end
            end
            lines.push_back(line);
        end
    endfunction

    //=========================================================================
    // Base Configuration Class
    //=========================================================================
    class vortex_cxl_config extends uvm_object;
        `uvm_object_utils(vortex_cxl_config)

        // Memory configuration
        cxl_mem_map_t mem_map;

        // VIP configuration
        bit enable_coverage;
        bit enable_protocol_checks;
        int max_outstanding_txns;

        // Vortex configuration
        int num_clusters;
        int num_cores;
        int num_warps;
        int num_threads;

        function new(string name = "vortex_cxl_config");
            super.new(name);
            mem_map = DEFAULT_MEM_MAP;
            enable_coverage = 1;
            enable_protocol_checks = 1;
            max_outstanding_txns = 64;
            num_clusters = 1;
            num_cores = 4;
            num_warps = 8;
            num_threads = 32;
        endfunction
    endclass

endpackage

`endif // VORTEX_CXL_UVM_PKG_SV
