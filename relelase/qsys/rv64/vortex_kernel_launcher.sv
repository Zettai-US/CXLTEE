// vortex_kernel_launcher.sv
// Kernel Launcher for Vortex GPU
// Parses descriptors and launches GPU kernels

`include "cxl_memuring_pkg.sv"
`include "cxl_memuring_vortex_pkg.sv"

module vortex_kernel_launcher
    import cxl_memuring_pkg::*;
    import cxl_memuring_vortex_pkg::*;
(
    input  logic        clk,
    input  logic        rst_n,

    // Descriptor input (from Queue Manager)
    input  logic        desc_valid,
    output logic        desc_ready,
    input  sqe_vx_t     desc_in,

    // Vortex GPU control interface (to Vortex Wrapper)
    output logic        kernel_launch_valid,
    input  logic        kernel_launch_ready,
    output sqe_vx_t     kernel_desc_out,

    // Kernel completion (from Vortex Wrapper)
    input  logic        kernel_done,
    input  logic [63:0] kernel_cycles,
    input  logic [63:0] kernel_perf_counters[8],

    // Completion output (to Queue Manager)
    output logic        completion_valid,
    input  logic        completion_ready,
    output cqe_t        completion_out,

    // AXI Master for parameter allocation (simplified - no actual memory allocation here)
    // In full implementation, this would manage device memory for kernel parameters
    output logic [63:0] param_alloc_addr,
    output logic        param_alloc_valid,
    input  logic        param_alloc_ready
);

    // ========================================================================
    // State Machine
    // ========================================================================

    typedef enum logic [3:0] {
        STATE_IDLE,
        STATE_PARSE_DESC,
        STATE_ALLOC_PARAMS,
        STATE_PACK_PARAMS,
        STATE_LAUNCH_KERNEL,
        STATE_WAIT_DONE,
        STATE_COLLECT_PERF,
        STATE_WRITE_COMPLETION,
        STATE_ERROR
    } state_t;

    state_t state, next_state;

    // ========================================================================
    // Registers
    // ========================================================================

    sqe_vx_t current_desc;
    cqe_t    current_cqe;
    logic [63:0] allocated_param_addr;
    logic [15:0] timeout_counter;
    logic [63:0] launch_start_cycle;

    // Performance counters (accumulated)
    logic [63:0] total_cycles;
    logic [63:0] compute_cycles;
    logic [63:0] memory_cycles;

    // ========================================================================
    // State Machine Logic
    // ========================================================================

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= STATE_IDLE;
        end else begin
            state <= next_state;
        end
    end

    always_comb begin
        next_state = state;

        case (state)
            STATE_IDLE: begin
                if (desc_valid && desc_ready) begin
                    next_state = STATE_PARSE_DESC;
                end
            end

            STATE_PARSE_DESC: begin
                // Check if descriptor is valid
                if (is_valid_vx_sqe(current_desc)) begin
                    next_state = STATE_ALLOC_PARAMS;
                end else begin
                    next_state = STATE_ERROR;
                end
            end

            STATE_ALLOC_PARAMS: begin
                // Allocate device memory for kernel parameters
                if (param_alloc_valid && param_alloc_ready) begin
                    next_state = STATE_PACK_PARAMS;
                end
            end

            STATE_PACK_PARAMS: begin
                // Pack descriptor fields into kernel parameter structure
                // (In this simplified version, we skip actual memory write)
                next_state = STATE_LAUNCH_KERNEL;
            end

            STATE_LAUNCH_KERNEL: begin
                if (kernel_launch_valid && kernel_launch_ready) begin
                    next_state = STATE_WAIT_DONE;
                end
            end

            STATE_WAIT_DONE: begin
                if (kernel_done) begin
                    next_state = STATE_COLLECT_PERF;
                end else if (timeout_counter >= 16'hFFFF) begin
                    next_state = STATE_ERROR;
                end
            end

            STATE_COLLECT_PERF: begin
                next_state = STATE_WRITE_COMPLETION;
            end

            STATE_WRITE_COMPLETION: begin
                if (completion_valid && completion_ready) begin
                    next_state = STATE_IDLE;
                end
            end

            STATE_ERROR: begin
                // Write error completion
                if (completion_valid && completion_ready) begin
                    next_state = STATE_IDLE;
                end
            end

            default: next_state = STATE_IDLE;
        endcase
    end

    // ========================================================================
    // Datapath Logic
    // ========================================================================

    // Descriptor input
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            current_desc <= '0;
            desc_ready <= 1'b1;
        end else begin
            case (state)
                STATE_IDLE: begin
                    desc_ready <= 1'b1;
                    if (desc_valid && desc_ready) begin
                        current_desc <= desc_in;
                        desc_ready <= 1'b0;
                    end
                end

                STATE_WRITE_COMPLETION, STATE_ERROR: begin
                    if (completion_valid && completion_ready) begin
                        desc_ready <= 1'b1;
                    end
                end

                default: desc_ready <= 1'b0;
            endcase
        end
    end

    // Parameter allocation (simplified - just assign fixed addresses)
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            allocated_param_addr <= 64'h0;
            param_alloc_valid <= 1'b0;
        end else begin
            case (state)
                STATE_ALLOC_PARAMS: begin
                    // In real implementation, request memory from allocator
                    // For now, use fixed parameter buffer at 0x0000_0001_0000
                    allocated_param_addr <= 64'h0000_0001_0000;
                    param_alloc_valid <= 1'b1;
                end

                default: begin
                    param_alloc_valid <= 1'b0;
                end
            endcase
        end
    end

    assign param_alloc_addr = allocated_param_addr;

    // Kernel launch
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            kernel_launch_valid <= 1'b0;
            kernel_desc_out <= '0;
        end else begin
            case (state)
                STATE_LAUNCH_KERNEL: begin
                    kernel_launch_valid <= 1'b1;
                    kernel_desc_out <= current_desc;
                    // Update kernel parameter pointer with allocated address
                    kernel_desc_out.kernel_param_ptr <= allocated_param_addr;
                end

                default: begin
                    kernel_launch_valid <= 1'b0;
                end
            endcase
        end
    end

    // Timeout counter
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            timeout_counter <= 16'h0;
        end else begin
            if (state == STATE_WAIT_DONE) begin
                timeout_counter <= timeout_counter + 1;
            end else begin
                timeout_counter <= 16'h0;
            end
        end
    end

    // Launch cycle tracking
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            launch_start_cycle <= 64'h0;
        end else begin
            if (state == STATE_LAUNCH_KERNEL) begin
                launch_start_cycle <= total_cycles;
            end
        end
    end

    // Performance counter collection
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            total_cycles <= 64'h0;
            compute_cycles <= 64'h0;
            memory_cycles <= 64'h0;
        end else begin
            // Always increment total cycles
            total_cycles <= total_cycles + 1;

            if (state == STATE_COLLECT_PERF) begin
                // Copy from Vortex GPU performance counters
                compute_cycles <= kernel_perf_counters[0];
                memory_cycles <= kernel_perf_counters[2];
            end
        end
    end

    // Completion queue entry generation
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            current_cqe <= '0;
            completion_valid <= 1'b0;
        end else begin
            case (state)
                STATE_WRITE_COMPLETION: begin
                    completion_valid <= 1'b1;

                    // Fill CQE fields
                    current_cqe.user_data <= current_desc.user_data;
                    current_cqe.result <= 32'h0;  // Success

                    // Calculate bytes transferred
                    current_cqe.bytes_xfered <= calc_total_threads(current_desc) *
                                                 current_desc.elem_sz;

                    // Performance counters
                    current_cqe.cycles_total <= kernel_cycles;
                    current_cqe.cycles_compute <= compute_cycles;
                    current_cqe.cycles_memory <= memory_cycles;
                    current_cqe.cache_misses <= kernel_perf_counters[6][31:0];
                    current_cqe.tlb_misses <= kernel_perf_counters[7][31:0];

                    // No fault
                    current_cqe.fault_addr <= 64'h0;
                    current_cqe.fault_reason <= 32'h0;
                end

                STATE_ERROR: begin
                    completion_valid <= 1'b1;

                    // Fill error CQE
                    current_cqe.user_data <= current_desc.user_data;
                    current_cqe.result <= 32'hFFFF_FFFF;  // Error code
                    current_cqe.bytes_xfered <= 32'h0;

                    // Performance counters (partial)
                    current_cqe.cycles_total <= total_cycles - launch_start_cycle;
                    current_cqe.cycles_compute <= 64'h0;
                    current_cqe.cycles_memory <= 64'h0;
                    current_cqe.cache_misses <= 32'h0;
                    current_cqe.tlb_misses <= 32'h0;

                    // Fault information
                    if (timeout_counter >= 16'hFFFF) begin
                        current_cqe.fault_reason <= 32'h0000_0003;  // TIMEOUT
                    end else begin
                        current_cqe.fault_reason <= 32'h0000_0021;  // INVALID_PATTERN
                    end
                    current_cqe.fault_addr <= 64'h0;
                end

                default: begin
                    if (completion_valid && completion_ready) begin
                        completion_valid <= 1'b0;
                    end
                end
            endcase
        end
    end

    assign completion_out = current_cqe;

    // ========================================================================
    // Debug and Assertions
    // ========================================================================

    `ifdef SIMULATION
        // Check for valid descriptor
        property p_valid_desc;
            @(posedge clk) disable iff (!rst_n)
            (state == STATE_PARSE_DESC) |-> is_valid_vx_sqe(current_desc);
        endproperty
        assert property (p_valid_desc) else
            $error("Invalid descriptor detected in PARSE_DESC state");

        // Check for timeout
        property p_no_timeout;
            @(posedge clk) disable iff (!rst_n)
            (state == STATE_WAIT_DONE) |-> (timeout_counter < 16'hFFFF);
        endproperty
        assert property (p_no_timeout) else
            $warning("Kernel execution timeout");

        // Monitor kernel launch
        always @(posedge clk) begin
            if (kernel_launch_valid && kernel_launch_ready) begin
                $display("[LAUNCHER] Kernel launched: grid=(%0d,%0d,%0d), block=(%0d,%0d,%0d)",
                         kernel_desc_out.grid_x, kernel_desc_out.grid_y, kernel_desc_out.grid_z,
                         kernel_desc_out.block_x, kernel_desc_out.block_y, kernel_desc_out.block_z);
            end
        end

        // Monitor completion
        always @(posedge clk) begin
            if (completion_valid && completion_ready) begin
                $display("[LAUNCHER] Completion: user_data=0x%016x, result=0x%08x, cycles=%0d",
                         completion_out.user_data, completion_out.result,
                         completion_out.cycles_total);
            end
        end
    `endif

endmodule
