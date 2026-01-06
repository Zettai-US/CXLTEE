// emif_cal_one_ch.sv - Single channel EMIF calibration wrapper
// Wraps emif_cal_two_ch for single channel operation (MC_CHANNEL=1)
// Auto-generated wrapper for IA-780i x64 DDR4 non-ECC configuration

module emif_cal_one_ch (
    output logic         calbus_clk,
    output logic         calbus_read_0,
    output logic         calbus_write_0,
    output logic [19:0]  calbus_address_0,
    output logic [31:0]  calbus_wdata_0,
    input  logic [31:0]  calbus_rdata_0,
    input  logic [4095:0] calbus_seq_param_tbl_0
);

    // Internal wires for unused channel 1
    logic         calbus_read_1_unused;
    logic         calbus_write_1_unused;
    logic [19:0]  calbus_address_1_unused;
    logic [31:0]  calbus_wdata_1_unused;

    // Instantiate two-channel calibration IP
    emif_cal_two_ch emif_cal_two_ch_inst (
        .calbus_clk             (calbus_clk),

        // Channel 0 - connected
        .calbus_read_0          (calbus_read_0),
        .calbus_write_0         (calbus_write_0),
        .calbus_address_0       (calbus_address_0),
        .calbus_wdata_0         (calbus_wdata_0),
        .calbus_rdata_0         (calbus_rdata_0),
        .calbus_seq_param_tbl_0 (calbus_seq_param_tbl_0),

        // Channel 1 - unused, tied off
        .calbus_read_1          (calbus_read_1_unused),
        .calbus_write_1         (calbus_write_1_unused),
        .calbus_address_1       (calbus_address_1_unused),
        .calbus_wdata_1         (calbus_wdata_1_unused),
        .calbus_rdata_1         (32'h0),
        .calbus_seq_param_tbl_1 (4096'h0)
    );

endmodule
