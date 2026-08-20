// fifo2_top.sv — Dual-clock / Single-clock FIFO wrapper
//
// Wraps Altera's dcfifo (async) or scfifo (sync) megafunction with
// a unified port interface used by axi4_async_bridge.sv.
//
// SCFIFO_MODE=0 → dual-clock (dcfifo):  w_clk / r_clk independent
// SCFIFO_MODE=1 → single-clock (scfifo): uses 'clk' port only

module fifo2_top #(
    parameter SCFIFO_MODE               = 0,
    parameter DATAWIDTH                 = 64,
    parameter RAM_BLK_TYPE              = "M20K",
    parameter USEDWIDTH                 = 5,
    parameter USE_ACLR_PORT             = 1,
    parameter WRPTR_GRY_SYNC_CHAIN_LEN = 3,
    parameter RDPTR_GRY_SYNC_CHAIN_LEN = 3
)(
    // Single-clock mode ports (SCFIFO_MODE=1)
    input  logic                    clk,
    input  logic                    aclr,
    input  logic                    sclr,

    // Dual-clock write side
    input  logic                    w_clk,
    input  logic                    w_aclr,
    input  logic                    w_sclr,
    input  logic                    w_req,
    input  logic [DATAWIDTH-1:0]    w_data,
    output logic                    w_full,
    output logic [USEDWIDTH-1:0]    w_usedw,
    output logic                    w_ready,

    // Dual-clock read side
    input  logic                    r_clk,
    input  logic                    r_aclr,
    input  logic                    r_sclr,
    input  logic                    r_req,
    output logic [DATAWIDTH-1:0]    r_data,
    output logic                    r_empty,
    output logic [USEDWIDTH-1:0]    r_usedw,
    output logic                    r_valid
);

    localparam DEPTH = 1 << (USEDWIDTH - 1);

    generate
    if (SCFIFO_MODE == 0) begin : gen_dcfifo
        // ============================================================
        // Dual-clock async FIFO using Altera dcfifo megafunction
        // ============================================================
        logic dc_rdempty;
        logic dc_wrfull;
        logic [USEDWIDTH-2:0] dc_wrusedw, dc_rdusedw;

        dcfifo #(
            .intended_device_family ("Agilex 7"),
            .lpm_numwords           (DEPTH),
            .lpm_showahead          ("ON"),
            .lpm_type               ("dcfifo"),
            .lpm_width              (DATAWIDTH),
            .lpm_widthu             (USEDWIDTH - 1),
            .overflow_checking      ("ON"),
            .rdsync_delaypipe       (RDPTR_GRY_SYNC_CHAIN_LEN),
            .underflow_checking     ("ON"),
            .use_eab                ("ON"),
            .wrsync_delaypipe       (WRPTR_GRY_SYNC_CHAIN_LEN),
            .read_aclr_synch        ("ON"),
            .write_aclr_synch       ("ON")
        ) u_dcfifo (
            .wrclk      (w_clk),
            .wrreq      (w_req && !dc_wrfull),
            .data       (w_data),
            .wrfull     (dc_wrfull),
            .wrusedw    (dc_wrusedw),
            .aclr       (w_aclr || r_aclr),
            .rdclk      (r_clk),
            .rdreq      (r_req && !dc_rdempty),
            .q          (r_data),
            .rdempty    (dc_rdempty),
            .rdusedw    (dc_rdusedw),
            .eccstatus  ()
        );

        assign w_full  = dc_wrfull;
        assign w_usedw = {1'b0, dc_wrusedw};
        assign w_ready = !dc_wrfull;
        assign r_empty = dc_rdempty;
        assign r_usedw = {1'b0, dc_rdusedw};

        // r_valid: showahead mode means data is available when !empty
        // Register for cleaner timing
        logic r_valid_r;
        always_ff @(posedge r_clk or posedge r_aclr) begin
            if (r_aclr)
                r_valid_r <= 1'b0;
            else
                r_valid_r <= !dc_rdempty;
        end
        assign r_valid = r_valid_r;

    end else begin : gen_scfifo
        // ============================================================
        // Single-clock sync FIFO using Altera scfifo megafunction
        // ============================================================
        logic sc_empty, sc_full;
        logic [USEDWIDTH-2:0] sc_usedw;

        scfifo #(
            .intended_device_family ("Agilex 7"),
            .lpm_numwords           (DEPTH),
            .lpm_showahead          ("ON"),
            .lpm_type               ("scfifo"),
            .lpm_width              (DATAWIDTH),
            .lpm_widthu             (USEDWIDTH - 1),
            .overflow_checking      ("ON"),
            .underflow_checking     ("ON"),
            .use_eab                ("ON")
        ) u_scfifo (
            .clock      (clk),
            .aclr       (aclr),
            .sclr       (sclr),
            .wrreq      (w_req && !sc_full),
            .data       (w_data),
            .full       (sc_full),
            .usedw      (sc_usedw),
            .rdreq      (r_req && !sc_empty),
            .q          (r_data),
            .empty      (sc_empty),
            .eccstatus  (),
            .almost_full(),
            .almost_empty()
        );

        assign w_full  = sc_full;
        assign w_usedw = {1'b0, sc_usedw};
        assign w_ready = !sc_full;
        assign r_empty = sc_empty;
        assign r_usedw = {1'b0, sc_usedw};

        logic r_valid_r;
        always_ff @(posedge clk or posedge aclr) begin
            if (aclr)
                r_valid_r <= 1'b0;
            else
                r_valid_r <= !sc_empty;
        end
        assign r_valid = r_valid_r;
    end
    endgenerate

endmodule
