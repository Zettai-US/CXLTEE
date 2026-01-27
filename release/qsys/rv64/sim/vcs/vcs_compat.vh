// VCS Compatibility Header
// Redefines Vortex macros to work with VCS simulator
// Include this AFTER VX_define.vh

`ifdef VCS

// Undefine the original macros
`undef BUFFER_EX
`undef BUFFER
`undef NEG_EDGE
`undef POS_EDGE
`undef EDGE_TRIGGER

// Redefine with VCS-compatible naming (no __LINE__ concatenation)
`define BUFFER_EX(dst, src, ena, resetw, latency) \
    VX_pipe_register #( \
        .DATAW  ($bits(dst)), \
        .RESETW (resetw), \
        .DEPTH  (latency) \
    ) __buffer_``dst ( \
        .clk      (clk), \
        .reset    (reset), \
        .enable   (ena), \
        .data_in  (src), \
        .data_out (dst) \
    )

`define BUFFER(dst, src) `BUFFER_EX(dst, src, 1'b1, $bits(dst), 1)

`define NEG_EDGE(dst, src) \
    VX_edge_trigger #( \
        .POS  (0), \
        .INIT (0) \
    ) __neg_edge_``dst ( \
        .clk      (clk), \
        .reset    (reset), \
        .data_in  (src), \
        .data_out (dst) \
    )

`define POS_EDGE(dst, src) \
    VX_edge_trigger #( \
        .POS  (1), \
        .INIT (0) \
    ) __pos_edge_``dst ( \
        .clk      (clk), \
        .reset    (reset), \
        .data_in  (src), \
        .data_out (dst) \
    )

`define EDGE_TRIGGER(dst, src, pos, init) \
    VX_edge_trigger #( \
        .POS  (pos), \
        .INIT (init) \
    ) __edge_trigger_``dst ( \
        .clk      (clk), \
        .reset    (reset), \
        .data_in  (src), \
        .data_out (dst) \
    )

`endif
