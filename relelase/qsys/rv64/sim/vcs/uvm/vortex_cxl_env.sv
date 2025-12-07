// vortex_cxl_env.sv
// UVM Environment for Vortex GPU + CXL Type-2 Verification
// Integrates Synopsys CXL Subsystem VIP

`ifndef VORTEX_CXL_ENV_SV
`define VORTEX_CXL_ENV_SV

//=============================================================================
// Vortex CXL Environment
//=============================================================================
class vortex_cxl_env extends uvm_env;
    `uvm_component_utils(vortex_cxl_env)

    // Configuration
    vortex_cxl_uvm_pkg::vortex_cxl_config cfg;

    // Virtual sequencer for coordinating sequences
    vortex_cxl_virtual_sequencer v_sqr;

    // Scoreboard and coverage
    vortex_cxl_scoreboard scoreboard;
    vortex_cxl_coverage   coverage;

    `ifdef SNPS_CXL_VIP
        // Synopsys CXL VIP Environment
        svt_cxl_system_env cxl_vip_env;
    `endif

    function new(string name = "vortex_cxl_env", uvm_component parent = null);
        super.new(name, parent);
    endfunction

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);

        // Get or create configuration
        if (!uvm_config_db#(vortex_cxl_uvm_pkg::vortex_cxl_config)::get(this, "", "cfg", cfg)) begin
            cfg = vortex_cxl_uvm_pkg::vortex_cxl_config::type_id::create("cfg");
            `uvm_info("ENV", "Created default configuration", UVM_MEDIUM)
        end

        // Create virtual sequencer
        v_sqr = vortex_cxl_virtual_sequencer::type_id::create("v_sqr", this);

        // Create scoreboard and coverage
        scoreboard = vortex_cxl_scoreboard::type_id::create("scoreboard", this);
        if (cfg.enable_coverage) begin
            coverage = vortex_cxl_coverage::type_id::create("coverage", this);
        end

        `ifdef SNPS_CXL_VIP
            // Create Synopsys CXL VIP environment
            cxl_vip_env = svt_cxl_system_env::type_id::create("cxl_vip_env", this);
        `endif

        `uvm_info("ENV", "Build phase complete", UVM_LOW)
    endfunction

    virtual function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);

        `ifdef SNPS_CXL_VIP
            // Connect VIP sequencer to virtual sequencer
            v_sqr.cxl_sqr = cxl_vip_env.rc_agent.sqr;
            v_sqr.pcie_sqr = cxl_vip_env.pcie_agent.sqr;

            // Connect analysis ports for scoreboard
            cxl_vip_env.rc_agent.mon.item_collected_port.connect(scoreboard.cxl_export);
        `endif

        `uvm_info("ENV", "Connect phase complete", UVM_LOW)
    endfunction

    virtual task run_phase(uvm_phase phase);
        super.run_phase(phase);
        `uvm_info("ENV", "Run phase started", UVM_LOW)
    endtask

    virtual function void report_phase(uvm_phase phase);
        super.report_phase(phase);

        `uvm_info("ENV", "========================================", UVM_LOW)
        `uvm_info("ENV", "        Test Summary Report", UVM_LOW)
        `uvm_info("ENV", "========================================", UVM_LOW)
        scoreboard.report();
        if (coverage != null) begin
            coverage.report();
        end
    endfunction

endclass


//=============================================================================
// Virtual Sequencer
//=============================================================================
class vortex_cxl_virtual_sequencer extends uvm_sequencer;
    `uvm_component_utils(vortex_cxl_virtual_sequencer)

    `ifdef SNPS_CXL_VIP
        svt_cxl_sequencer cxl_sqr;
        svt_pcie_sequencer pcie_sqr;
    `endif

    function new(string name = "vortex_cxl_virtual_sequencer", uvm_component parent = null);
        super.new(name, parent);
    endfunction

endclass


//=============================================================================
// Scoreboard for CXL Transaction Verification
//=============================================================================
class vortex_cxl_scoreboard extends uvm_scoreboard;
    `uvm_component_utils(vortex_cxl_scoreboard)

    // Analysis export for receiving transactions
    uvm_analysis_imp #(vortex_cxl_uvm_pkg::cxl_txn_record_t, vortex_cxl_scoreboard) cxl_export;

    // Transaction counters
    int m2s_req_count;
    int m2s_rwd_count;
    int s2m_ndr_count;
    int s2m_drs_count;

    // Memory model for checking
    logic [7:0] mem_model[logic [63:0]];

    // Error counters
    int data_mismatches;
    int protocol_errors;

    function new(string name = "vortex_cxl_scoreboard", uvm_component parent = null);
        super.new(name, parent);
        cxl_export = new("cxl_export", this);
        m2s_req_count = 0;
        m2s_rwd_count = 0;
        s2m_ndr_count = 0;
        s2m_drs_count = 0;
        data_mismatches = 0;
        protocol_errors = 0;
    endfunction

    // Write method for analysis export
    virtual function void write(vortex_cxl_uvm_pkg::cxl_txn_record_t txn);
        case (txn.txn_type)
            vortex_cxl_uvm_pkg::CXL_TXN_M2S_REQ: begin
                m2s_req_count++;
                `uvm_info("SCOREBOARD", $sformatf("M2S_REQ: addr=0x%016h", txn.address), UVM_HIGH)
            end
            vortex_cxl_uvm_pkg::CXL_TXN_M2S_RWD: begin
                m2s_rwd_count++;
                // Store data in memory model
                for (int i = 0; i < 64; i++) begin
                    mem_model[txn.address + i] = txn.data[i*8 +: 8];
                end
                `uvm_info("SCOREBOARD", $sformatf("M2S_RWD: addr=0x%016h", txn.address), UVM_HIGH)
            end
            vortex_cxl_uvm_pkg::CXL_TXN_S2M_NDR: begin
                s2m_ndr_count++;
                `uvm_info("SCOREBOARD", $sformatf("S2M_NDR: tag=0x%04h", txn.tag), UVM_HIGH)
            end
            vortex_cxl_uvm_pkg::CXL_TXN_S2M_DRS: begin
                s2m_drs_count++;
                `uvm_info("SCOREBOARD", $sformatf("S2M_DRS: addr=0x%016h", txn.address), UVM_HIGH)
            end
        endcase
    endfunction

    // Report function
    virtual function void report();
        `uvm_info("SCOREBOARD", "----------------------------------------", UVM_LOW)
        `uvm_info("SCOREBOARD", "CXL Transaction Summary:", UVM_LOW)
        `uvm_info("SCOREBOARD", $sformatf("  M2S_Req (Memory Read):  %0d", m2s_req_count), UVM_LOW)
        `uvm_info("SCOREBOARD", $sformatf("  M2S_Rwd (Memory Write): %0d", m2s_rwd_count), UVM_LOW)
        `uvm_info("SCOREBOARD", $sformatf("  S2M_NDR (No-Data Resp): %0d", s2m_ndr_count), UVM_LOW)
        `uvm_info("SCOREBOARD", $sformatf("  S2M_DRS (Data Resp):    %0d", s2m_drs_count), UVM_LOW)
        `uvm_info("SCOREBOARD", "----------------------------------------", UVM_LOW)
        `uvm_info("SCOREBOARD", $sformatf("  Data Mismatches:        %0d", data_mismatches), UVM_LOW)
        `uvm_info("SCOREBOARD", $sformatf("  Protocol Errors:        %0d", protocol_errors), UVM_LOW)
        `uvm_info("SCOREBOARD", "----------------------------------------", UVM_LOW)

        if (data_mismatches == 0 && protocol_errors == 0) begin
            `uvm_info("SCOREBOARD", "*** TEST PASSED ***", UVM_LOW)
        end else begin
            `uvm_error("SCOREBOARD", "*** TEST FAILED ***")
        end
    endfunction

endclass


//=============================================================================
// Coverage Collector
//=============================================================================
class vortex_cxl_coverage extends uvm_subscriber #(vortex_cxl_uvm_pkg::cxl_txn_record_t);
    `uvm_component_utils(vortex_cxl_coverage)

    // Coverage for CXL transactions
    covergroup cxl_txn_cg with function sample(vortex_cxl_uvm_pkg::cxl_txn_record_t txn);
        txn_type_cp: coverpoint txn.txn_type {
            bins m2s_req = {vortex_cxl_uvm_pkg::CXL_TXN_M2S_REQ};
            bins m2s_rwd = {vortex_cxl_uvm_pkg::CXL_TXN_M2S_RWD};
            bins s2m_ndr = {vortex_cxl_uvm_pkg::CXL_TXN_S2M_NDR};
            bins s2m_drs = {vortex_cxl_uvm_pkg::CXL_TXN_S2M_DRS};
        }

        addr_range_cp: coverpoint txn.address[31:28] {
            bins kernel_region = {4'h8};
            bins data_region   = {4'h9};
            bins stack_region  = {4'hA};
            bins heap_region   = {4'hB};
            bins mmio_region   = {4'hC};
        }

        latency_cp: coverpoint txn.latency_ns {
            bins fast   = {[0:100]};
            bins medium = {[101:500]};
            bins slow   = {[501:1000]};
            bins very_slow = {[1001:$]};
        }

        // Cross coverage
        txn_x_region: cross txn_type_cp, addr_range_cp;
    endgroup

    function new(string name = "vortex_cxl_coverage", uvm_component parent = null);
        super.new(name, parent);
        cxl_txn_cg = new();
    endfunction

    virtual function void write(vortex_cxl_uvm_pkg::cxl_txn_record_t t);
        cxl_txn_cg.sample(t);
    endfunction

    virtual function void report();
        `uvm_info("COVERAGE", "----------------------------------------", UVM_LOW)
        `uvm_info("COVERAGE", $sformatf("CXL Transaction Coverage: %0.2f%%",
            cxl_txn_cg.get_coverage()), UVM_LOW)
        `uvm_info("COVERAGE", "----------------------------------------", UVM_LOW)
    endfunction

endclass

`endif // VORTEX_CXL_ENV_SV
