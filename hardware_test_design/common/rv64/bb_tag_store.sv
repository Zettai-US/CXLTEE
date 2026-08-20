// bb_tag_store.sv — BRAM-based GCM Authentication Tag Shadow Array
//
// Stores 128-bit AES-GCM authentication tags indexed by cacheline offset
// within the bounce buffer.  Each tag corresponds to a 64-byte (512-bit)
// cacheline that was re-encrypted K1→K2 on write ingress.
//
// On reads, the stored K2 tag is retrieved and fed to the AES-GCM decrypt
// instance for integrity verification.
//
// Implementation: inferred true dual-port BRAM (1 write port, 1 read port).
// Quartus/Agilex will map this to M20K block RAM.
//
// Default sizing: 4 MB bounce buffer / 64 B per cacheline = 65536 entries
//                 65536 × 128 bits = 1 MB of tag storage (~50 M20K blocks)

module bb_tag_store #(
    parameter int TAG_WIDTH  = 128,
    parameter int DEPTH_LOG2 = 16       // 2^16 = 65536 entries (4 MB BB)
)(
    input  logic                    clk,
    input  logic                    rst_n,

    // Write port (from write drain FSM)
    input  logic                    wr_en,
    input  logic [DEPTH_LOG2-1:0]   wr_addr,
    input  logic [TAG_WIDTH-1:0]    wr_data,

    // Read port (from read FSM)
    input  logic                    rd_en,
    input  logic [DEPTH_LOG2-1:0]   rd_addr,
    output logic [TAG_WIDTH-1:0]    rd_data,
    output logic                    rd_valid
);

    // =====================================================================
    // BRAM inference (true dual-port, 1R1W)
    // =====================================================================
    // Quartus synthesis attribute to force M20K mapping
    (* ramstyle = "M20K" *)
    logic [TAG_WIDTH-1:0] tag_mem [0:(1 << DEPTH_LOG2)-1];

    // Write port
    always_ff @(posedge clk) begin
        if (wr_en)
            tag_mem[wr_addr] <= wr_data;
    end

    // Read port — 1-cycle latency
    logic [TAG_WIDTH-1:0] rd_data_r;
    logic                 rd_valid_r;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rd_data_r  <= '0;
            rd_valid_r <= 1'b0;
        end else begin
            rd_valid_r <= rd_en;
            if (rd_en)
                rd_data_r <= tag_mem[rd_addr];
        end
    end

    assign rd_data  = rd_data_r;
    assign rd_valid = rd_valid_r;

    // =====================================================================
    // Optional: initialization to zero on reset (synthesis will ignore
    // for BRAM, but useful for simulation)
    // =====================================================================
    `ifdef SIMULATION
    initial begin
        for (int i = 0; i < (1 << DEPTH_LOG2); i++)
            tag_mem[i] = '0;
    end
    `endif

endmodule
