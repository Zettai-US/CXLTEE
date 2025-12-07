// vortex_cxl_tests.sv
// UVM Tests for Vortex GPU + CXL Type-2 Verification

`ifndef VORTEX_CXL_TESTS_SV
`define VORTEX_CXL_TESTS_SV

//=============================================================================
// Base Test Class
//=============================================================================
class vortex_cxl_base_test extends uvm_test;
    `uvm_component_utils(vortex_cxl_base_test)

    // Environment
    vortex_cxl_env env;

    // Configuration
    vortex_cxl_uvm_pkg::vortex_cxl_config cfg;

    // Test parameters (can be overridden via plusargs)
    string kernel_file;
    int timeout_ns;

    function new(string name = "vortex_cxl_base_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);

        // Create configuration
        cfg = vortex_cxl_uvm_pkg::vortex_cxl_config::type_id::create("cfg");

        // Get plusargs
        if (!$value$plusargs("KERNEL=%s", kernel_file)) begin
            kernel_file = "/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin";
        end
        if (!$value$plusargs("TIMEOUT=%d", timeout_ns)) begin
            timeout_ns = 100000000;  // 100ms default
        end

        `uvm_info("TEST", $sformatf("Kernel file: %s", kernel_file), UVM_LOW)
        `uvm_info("TEST", $sformatf("Timeout: %0d ns", timeout_ns), UVM_LOW)

        // Store config in database
        uvm_config_db#(vortex_cxl_uvm_pkg::vortex_cxl_config)::set(this, "env", "cfg", cfg);

        // Create environment
        env = vortex_cxl_env::type_id::create("env", this);
    endfunction

    virtual function void end_of_elaboration_phase(uvm_phase phase);
        super.end_of_elaboration_phase(phase);
        uvm_top.print_topology();
    endfunction

    virtual task run_phase(uvm_phase phase);
        phase.raise_objection(this);
        `uvm_info("TEST", "=== Test Started ===", UVM_LOW)

        // Run test-specific sequence
        run_test_sequence();

        `uvm_info("TEST", "=== Test Ended ===", UVM_LOW)
        phase.drop_objection(this);
    endtask

    // Override in derived tests
    virtual task run_test_sequence();
        `uvm_info("TEST", "Base test - no sequence", UVM_LOW)
    endtask

endclass


//=============================================================================
// Test: Basic Kernel Load and Execute
//=============================================================================
class vortex_basic_kernel_test extends vortex_cxl_base_test;
    `uvm_component_utils(vortex_basic_kernel_test)

    function new(string name = "vortex_basic_kernel_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual task run_test_sequence();
        vortex_complete_exec_seq exec_seq;

        `uvm_info("TEST", "Running basic kernel test...", UVM_LOW)

        exec_seq = vortex_complete_exec_seq::type_id::create("exec_seq");
        exec_seq.kernel_file = kernel_file;
        exec_seq.grid_dim = '{1, 1, 1};
        exec_seq.block_dim = '{32, 1, 1};

        exec_seq.start(env.v_sqr);
    endtask

endclass


//=============================================================================
// Test: SGEMM Kernel (Matrix Multiplication)
//=============================================================================
class vortex_sgemm_test extends vortex_cxl_base_test;
    `uvm_component_utils(vortex_sgemm_test)

    function new(string name = "vortex_sgemm_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        // Override kernel file
        kernel_file = "/root/CXLMemUring/vortex/tests/regression/sgemm/kernel.vxbin";
    endfunction

    virtual task run_test_sequence();
        vortex_complete_exec_seq exec_seq;
        vortex_data_init_seq data_seq;

        `uvm_info("TEST", "Running SGEMM kernel test...", UVM_LOW)

        // First, initialize data (matrices A, B, C)
        data_seq = vortex_data_init_seq::type_id::create("data_seq");
        data_seq.init_sgemm_data(64, 64, 64);  // 64x64 matrices
        data_seq.start(env.v_sqr);

        // Then execute kernel
        exec_seq = vortex_complete_exec_seq::type_id::create("exec_seq");
        exec_seq.kernel_file = kernel_file;
        exec_seq.grid_dim = '{4, 4, 1};   // 4x4 grid
        exec_seq.block_dim = '{16, 16, 1}; // 16x16 block

        exec_seq.start(env.v_sqr);
    endtask

endclass


//=============================================================================
// Test: Convolution Kernel
//=============================================================================
class vortex_conv3_test extends vortex_cxl_base_test;
    `uvm_component_utils(vortex_conv3_test)

    function new(string name = "vortex_conv3_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        kernel_file = "/root/CXLMemUring/vortex/tests/regression/conv3/kernel.vxbin";
    endfunction

    virtual task run_test_sequence();
        vortex_complete_exec_seq exec_seq;

        `uvm_info("TEST", "Running Conv3 kernel test...", UVM_LOW)

        exec_seq = vortex_complete_exec_seq::type_id::create("exec_seq");
        exec_seq.kernel_file = kernel_file;
        exec_seq.grid_dim = '{1, 1, 1};
        exec_seq.block_dim = '{32, 1, 1};

        exec_seq.start(env.v_sqr);
    endtask

endclass


//=============================================================================
// Test: Memory Stress Test
//=============================================================================
class vortex_mstress_test extends vortex_cxl_base_test;
    `uvm_component_utils(vortex_mstress_test)

    function new(string name = "vortex_mstress_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        kernel_file = "/root/CXLMemUring/vortex/tests/regression/mstress/kernel.vxbin";
    endfunction

    virtual task run_test_sequence();
        vortex_complete_exec_seq exec_seq;

        `uvm_info("TEST", "Running memory stress test...", UVM_LOW)

        exec_seq = vortex_complete_exec_seq::type_id::create("exec_seq");
        exec_seq.kernel_file = kernel_file;
        exec_seq.grid_dim = '{4, 1, 1};
        exec_seq.block_dim = '{32, 1, 1};

        exec_seq.start(env.v_sqr);
    endtask

endclass


//=============================================================================
// Test: Divergent Execution Test
//=============================================================================
class vortex_diverge_test extends vortex_cxl_base_test;
    `uvm_component_utils(vortex_diverge_test)

    function new(string name = "vortex_diverge_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        kernel_file = "/root/CXLMemUring/vortex/tests/regression/diverge/kernel.vxbin";
    endfunction

    virtual task run_test_sequence();
        vortex_complete_exec_seq exec_seq;

        `uvm_info("TEST", "Running divergent execution test...", UVM_LOW)

        exec_seq = vortex_complete_exec_seq::type_id::create("exec_seq");
        exec_seq.kernel_file = kernel_file;
        exec_seq.grid_dim = '{1, 1, 1};
        exec_seq.block_dim = '{32, 1, 1};

        exec_seq.start(env.v_sqr);
    endtask

endclass


//=============================================================================
// Test: All Regression Tests
//=============================================================================
class vortex_regression_test extends vortex_cxl_base_test;
    `uvm_component_utils(vortex_regression_test)

    string kernel_files[$] = '{
        "/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin",
        "/root/CXLMemUring/vortex/tests/regression/demo/kernel.vxbin",
        "/root/CXLMemUring/vortex/tests/regression/vecadd/kernel.vxbin",
        "/root/CXLMemUring/vortex/tests/regression/sgemm/kernel.vxbin",
        "/root/CXLMemUring/vortex/tests/regression/conv3/kernel.vxbin",
        "/root/CXLMemUring/vortex/tests/regression/diverge/kernel.vxbin",
        "/root/CXLMemUring/vortex/tests/regression/printf/kernel.vxbin"
    };

    int passed_count;
    int failed_count;

    function new(string name = "vortex_regression_test", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual task run_test_sequence();
        vortex_complete_exec_seq exec_seq;

        passed_count = 0;
        failed_count = 0;

        `uvm_info("TEST", "==============================================", UVM_LOW)
        `uvm_info("TEST", " Running Vortex Regression Test Suite", UVM_LOW)
        `uvm_info("TEST", $sformatf(" %0d kernels to test", kernel_files.size()), UVM_LOW)
        `uvm_info("TEST", "==============================================", UVM_LOW)

        foreach (kernel_files[i]) begin
            `uvm_info("TEST", $sformatf("\n>>> Test %0d/%0d: %s",
                i+1, kernel_files.size(), kernel_files[i]), UVM_LOW)

            exec_seq = vortex_complete_exec_seq::type_id::create($sformatf("exec_seq_%0d", i));
            exec_seq.kernel_file = kernel_files[i];
            exec_seq.grid_dim = '{1, 1, 1};
            exec_seq.block_dim = '{32, 1, 1};

            fork
                begin
                    exec_seq.start(env.v_sqr);
                    passed_count++;
                end
                begin
                    #(timeout_ns * 1ns);
                    `uvm_error("TEST", $sformatf("Timeout on kernel: %s", kernel_files[i]))
                    failed_count++;
                end
            join_any
            disable fork;
        end

        `uvm_info("TEST", "==============================================", UVM_LOW)
        `uvm_info("TEST", " Regression Summary", UVM_LOW)
        `uvm_info("TEST", $sformatf(" Passed: %0d", passed_count), UVM_LOW)
        `uvm_info("TEST", $sformatf(" Failed: %0d", failed_count), UVM_LOW)
        `uvm_info("TEST", "==============================================", UVM_LOW)
    endtask

endclass


//=============================================================================
// Helper Sequence: Data Initialization
//=============================================================================
class vortex_data_init_seq extends uvm_sequence;
    `uvm_object_utils(vortex_data_init_seq)

    logic [63:0] data_base;
    logic [31:0] data_words[$];

    function new(string name = "vortex_data_init_seq");
        super.new(name);
        data_base = vortex_cxl_uvm_pkg::DEFAULT_MEM_MAP.data_region;
    endfunction

    // Initialize SGEMM data (matrices)
    function void init_sgemm_data(int M, int N, int K);
        int matrix_size;

        data_words = {};

        // Matrix dimensions
        data_words.push_back(M);
        data_words.push_back(N);
        data_words.push_back(K);
        data_words.push_back(0);  // padding

        // Matrix A (M x K) - random values
        matrix_size = M * K;
        for (int i = 0; i < matrix_size; i++) begin
            data_words.push_back($urandom_range(0, 1000));
        end

        // Matrix B (K x N) - random values
        matrix_size = K * N;
        for (int i = 0; i < matrix_size; i++) begin
            data_words.push_back($urandom_range(0, 1000));
        end

        // Matrix C (M x N) - zeros (output)
        matrix_size = M * N;
        for (int i = 0; i < matrix_size; i++) begin
            data_words.push_back(0);
        end
    endfunction

    virtual task body();
        logic [511:0] cache_line;
        logic [63:0] addr;
        int word_idx;

        `uvm_info("DATA_INIT", $sformatf("Initializing %0d words at 0x%016h",
            data_words.size(), data_base), UVM_MEDIUM)

        addr = data_base;
        word_idx = 0;

        while (word_idx < data_words.size()) begin
            cache_line = '0;
            // Pack 16 words (64 bytes) per cache line
            for (int w = 0; w < 16 && word_idx < data_words.size(); w++) begin
                cache_line[w*32 +: 32] = data_words[word_idx];
                word_idx++;
            end

            // Send write transaction
            send_cxl_mem_write(addr, cache_line);
            addr += 64;
        end

        `uvm_info("DATA_INIT", "Data initialization complete", UVM_MEDIUM)
    endtask

    virtual task send_cxl_mem_write(
        input logic [63:0] addr,
        input logic [511:0] data
    );
        `uvm_info("DATA_INIT", $sformatf("M2S_RWD: addr=0x%016h", addr), UVM_HIGH)
        #100ns;  // Placeholder for actual VIP transaction
    endtask

endclass

`endif // VORTEX_CXL_TESTS_SV
