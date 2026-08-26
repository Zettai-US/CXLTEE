`timescale 1ns/1ps

// Select the status source used by CAFU/DVSEC memory readiness reporting.
// Both sources are synchronous to ip2hdm_clk; this module intentionally adds
// no state or clock-domain crossing.
module cxltee_training_ready_bridge #(
    parameter int CHANNELS = 2
) (
    input  logic                         use_external_status,
    input  logic [CHANNELS-1:0][4:0]     local_status,
    input  logic [CHANNELS-1:0][4:0]     external_status,
    output logic [CHANNELS-1:0][4:0]     selected_status
);

    assign selected_status = use_external_status ? external_status : local_status;

endmodule
