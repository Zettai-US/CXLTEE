// Verilator C++ testbench wrapper
// Provides main() entry point for Verilator simulation

#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vtb_rv64_cxl_bridge_with_bfm.h"

// Current simulation time
vluint64_t main_time = 0;

// Called by $time in Verilog
double sc_time_stamp() {
    return main_time;
}

int main(int argc, char** argv) {
    // Initialize Verilator
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);

    // Create DUT instance
    Vtb_rv64_cxl_bridge_with_bfm* top = new Vtb_rv64_cxl_bridge_with_bfm;

    // Create VCD trace
    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);  // Trace 99 levels of hierarchy
    tfp->open("rv64_cxl_bridge.vcd");

    // Run simulation
    printf("Starting simulation...\n");

    while (!Verilated::gotFinish() && main_time < 5000000) {
        // Evaluate model
        top->eval();

        // Dump trace data
        tfp->dump(main_time);

        // Increment time
        main_time++;
    }

    // Cleanup
    top->final();
    tfp->close();
    delete top;
    delete tfp;

    printf("Simulation finished at time %lu\n", main_time);

    return 0;
}
