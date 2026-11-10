// avmm_cdc_bridge.sv — Avalon-MM clock domain crossing bridge
//
// Bridges single-beat Avalon-MM transactions between two async clock domains
// using a toggle-handshake protocol with 2FF synchronizers.
//
// One outstanding transaction at a time. Data passes safely because
// the toggle handshake guarantees stability before the receiver samples.

module avmm_cdc_bridge #(
    parameter ADDR_W  = 26,
    parameter DATA_W  = 512,
    parameter BE_W    = 64,
    parameter BURST_W = 7
)(
    // Master side (source clock — e.g. ip2hdm_clk)
    input  logic              m_clk,
    input  logic              m_rst_n,
    input  logic              m_read,
    input  logic              m_write,
    input  logic [ADDR_W-1:0] m_address,
    input  logic [DATA_W-1:0] m_writedata,
    input  logic [BE_W-1:0]   m_byteenable,
    input  logic [BURST_W-1:0] m_burstcount,
    output logic              m_ready,
    output logic [DATA_W-1:0] m_readdata,
    output logic              m_readdatavalid,
    input  logic              m_flush_active,
    input  logic              m_flush_epoch,
    output logic              m_flush_done,
    output logic              m_flush_ack_epoch,

    // Slave side (destination clock — e.g. emif_usr_clk)
    input  logic              s_clk,
    input  logic              s_rst_n,
    output logic              s_read,
    output logic              s_write,
    output logic [ADDR_W-1:0] s_address,
    output logic [DATA_W-1:0] s_writedata,
    output logic [BE_W-1:0]   s_byteenable,
    output logic [BURST_W-1:0] s_burstcount,
    input  logic              s_ready,
    input  logic [DATA_W-1:0] s_readdata,
    input  logic              s_readdatavalid,
    input  logic              s_flush_active,
    input  logic              s_flush_epoch,
    output logic              s_flush_done,
    output logic              s_flush_ack_epoch
);

    // ====================================================================
    // Toggle handshake signals
    // ====================================================================
    logic req_toggle_m;   // toggled in m_clk on new request
    logic ack_toggle_s;   // toggled in s_clk on completion

    // 2FF synchronizers: req_toggle → s_clk, ack_toggle → m_clk
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic [1:0] req_sync;
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic [1:0] ack_sync;

    wire req_toggle_s = req_sync[1];
    wire ack_toggle_m = ack_sync[1];
    wire m_flush_needed = m_flush_active ||
                          (m_flush_epoch != m_flush_ack_epoch);
    wire s_flush_needed = s_flush_active ||
                          (s_flush_epoch != s_flush_ack_epoch);

    assign m_flush_done = (m_flush_ack_epoch == m_flush_epoch);
    assign s_flush_done = (s_flush_ack_epoch == s_flush_epoch);

    always_ff @(posedge s_clk or negedge s_rst_n)
        if (!s_rst_n)          req_sync <= 2'b0;
        else if (s_flush_needed) req_sync <= {2{s_flush_epoch}};
        else                   req_sync <= {req_sync[0], req_toggle_m};

    always_ff @(posedge m_clk or negedge m_rst_n)
        if (!m_rst_n)          ack_sync <= 2'b0;
        else if (m_flush_needed) ack_sync <= {2{m_flush_epoch}};
        else                   ack_sync <= {ack_sync[0], ack_toggle_s};

    // Busy when req_toggle and ack_toggle differ (from each domain's view)
    wire m_busy = (req_toggle_m != ack_toggle_m);

    // ====================================================================
    // Request capture register (written in m_clk, read in s_clk)
    // Safe: data is stable before req_toggle is toggled, and the 2FF
    // synchronizer delay ensures the slave sees stable data.
    // ====================================================================
    logic              req_read_r, req_write_r;
    logic [ADDR_W-1:0] req_addr_r;
    logic [DATA_W-1:0] req_wdata_r;
    logic [BE_W-1:0]   req_be_r;
    logic [BURST_W-1:0] req_burst_r;
    logic              req_is_read_r;

    // ====================================================================
    // Read response capture register (written in s_clk, read in m_clk)
    // Safe: data stable before ack_toggle is toggled.
    // ====================================================================
    logic [DATA_W-1:0] rdata_cap;

    // ====================================================================
    // Master side (m_clk)
    // ====================================================================
    logic ack_toggle_m_prev;

    always_ff @(posedge m_clk or negedge m_rst_n) begin
        if (!m_rst_n) begin
            req_toggle_m    <= 1'b0;
            req_read_r      <= 1'b0;
            req_write_r     <= 1'b0;
            req_addr_r      <= '0;
            req_wdata_r     <= '0;
            req_be_r        <= '0;
            req_burst_r     <= '0;
            req_is_read_r   <= 1'b0;
            ack_toggle_m_prev <= 1'b0;
            m_flush_ack_epoch <= 1'b0;
        end else begin
            ack_toggle_m_prev <= ack_toggle_m;

            if (m_flush_needed) begin
                req_toggle_m <= m_flush_epoch;
                req_read_r <= 1'b0;
                req_write_r <= 1'b0;
                req_addr_r <= '0;
                req_wdata_r <= '0;
                req_be_r <= '0;
                req_burst_r <= '0;
                req_is_read_r <= 1'b0;
                ack_toggle_m_prev <= m_flush_epoch;
                m_flush_ack_epoch <= m_flush_epoch;
            end else if (!m_busy && (m_read || m_write)) begin
                req_read_r    <= m_read;
                req_write_r   <= m_write;
                req_addr_r    <= m_address;
                req_wdata_r   <= m_writedata;
                req_be_r      <= m_byteenable;
                req_burst_r   <= m_burstcount;
                req_is_read_r <= m_read;
                req_toggle_m  <= ~req_toggle_m;
            end
        end
    end

    // Accept request when idle
    assign m_ready = !m_busy && !m_flush_needed;

    // Read response: pulse readdatavalid when ack arrives and it was a read
    wire ack_edge = (ack_toggle_m != ack_toggle_m_prev);
    assign m_readdatavalid = ack_edge && req_is_read_r && !m_flush_needed;
    assign m_readdata      = m_flush_needed ? '0 : rdata_cap;

    // ====================================================================
    // Slave side (s_clk)
    // ====================================================================
    logic req_toggle_s_prev;
    wire  s_new_req = (req_toggle_s != req_toggle_s_prev);

    typedef enum logic [1:0] {
        S_IDLE,
        S_ISSUE,
        S_WAIT_RDATA,
        S_FAULT
    } s_state_t;

    s_state_t s_state;

    always_ff @(posedge s_clk or negedge s_rst_n) begin
        if (!s_rst_n) begin
            s_state          <= S_IDLE;
            ack_toggle_s     <= 1'b0;
            req_toggle_s_prev <= 1'b0;
            s_read           <= 1'b0;
            s_write          <= 1'b0;
            s_address        <= '0;
            s_writedata      <= '0;
            s_byteenable     <= '0;
            s_burstcount     <= '0;
            rdata_cap        <= '0;
            s_flush_ack_epoch <= 1'b0;
        end else begin
            req_toggle_s_prev <= req_toggle_s;

            if (s_flush_needed) begin
                s_state <= S_IDLE;
                ack_toggle_s <= s_flush_epoch;
                req_toggle_s_prev <= s_flush_epoch;
                s_read <= 1'b0;
                s_write <= 1'b0;
                s_address <= '0;
                s_writedata <= '0;
                s_byteenable <= '0;
                s_burstcount <= '0;
                rdata_cap <= '0;
                s_flush_ack_epoch <= s_flush_epoch;
            end else case (s_state)
                S_IDLE: begin
                    if (s_new_req) begin
                        // Present request to EMIF
                        s_read       <= req_read_r;
                        s_write      <= req_write_r;
                        s_address    <= req_addr_r;
                        s_writedata  <= req_wdata_r;
                        s_byteenable <= req_be_r;
                        s_burstcount <= req_burst_r;
                        s_state      <= S_ISSUE;
                    end
                end

                S_ISSUE: begin
                    if (s_ready) begin
                        // EMIF accepted the transaction
                        s_read  <= 1'b0;
                        s_write <= 1'b0;
                        if (req_read_r)
                            s_state <= S_WAIT_RDATA;
                        else begin
                            // Write done — ack immediately
                            ack_toggle_s <= ~ack_toggle_s;
                            s_state      <= S_IDLE;
                        end
                    end
                end

                S_WAIT_RDATA: begin
                    if (s_readdatavalid) begin
                        rdata_cap    <= s_readdata;
                        ack_toggle_s <= ~ack_toggle_s;
                        s_state      <= S_IDLE;
                    end
                end

                S_FAULT: begin
                    // Fail closed until an epoch flush realigns both toggle
                    // halves.  Do not acknowledge an operation whose state
                    // may have been corrupted.
                    s_state      <= S_FAULT;
                    s_read       <= 1'b0;
                    s_write      <= 1'b0;
                    s_address    <= '0;
                    s_writedata  <= '0;
                    s_byteenable <= '0;
                    s_burstcount <= '0;
                    rdata_cap    <= '0;
                end

                default: begin
                    s_state      <= S_FAULT;
                    s_read       <= 1'b0;
                    s_write      <= 1'b0;
                    s_address    <= '0;
                    s_writedata  <= '0;
                    s_byteenable <= '0;
                    s_burstcount <= '0;
                    rdata_cap    <= '0;
                end
            endcase
        end
    end

endmodule
