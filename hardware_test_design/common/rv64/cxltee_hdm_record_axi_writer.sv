// Authenticated secure-record write path for the CXL HDM.
//
// The R-Tile presents CXL.mem writes as independent 64-byte AXI transactions
// (AWLEN=0, WLAST=1), not as one AXI burst spanning an application record.
// This block therefore assembles one v1 record across contiguous cache-line
// transactions in on-die storage.  Intermediate B responses acknowledge only
// that protected buffering.  The response for the final tag line is withheld
// until K1 authentication, replay checks, K2 re-encryption, and all downstream
// single-beat DDR writes have completed.
//
// V1 records contain an eight-word header, a non-empty 64-byte-aligned payload,
// and a two-word GCM tag.  Consequently the final input and output cache line
// uses only its low 16 byte strobes.

`timescale 1ns/1ps

module cxltee_hdm_record_axi_writer #(
    parameter int MAX_RECORD_BYTES = 4096,
    parameter int ADDR_WIDTH = 52,
    parameter int ID_WIDTH = 8,
    parameter int LEN_WIDTH = 10,
    parameter int USER_WIDTH = 1
) (
    input  logic                       clk,
    input  logic                       rst_n,

    input  logic                       keys_valid,
    input  logic [255:0]               k1_key,
    input  logic [255:0]               k2_key,
    input  logic                       session_valid,
    input  logic                       session_update,
    input  logic                       session_revoke,
    output logic                       crypto_session_ready,
    input  logic [63:0]                session_id,
    input  logic [31:0]                epoch,
    input  logic                       direction,
    input  logic [15:0]                stream_id,
    input  logic [63:0]                initial_sequence,
    output logic                       busy,
    output logic                       security_error,
    output logic [23:0]                translator_error_status,

    input  logic                       s_awvalid,
    output logic                       s_awready,
    input  logic [ID_WIDTH-1:0]        s_awid,
    input  logic [ADDR_WIDTH-1:0]      s_awaddr,
    input  logic [LEN_WIDTH-1:0]       s_awlen,
    input  logic [2:0]                 s_awsize,
    input  logic [1:0]                 s_awburst,
    input  logic [2:0]                 s_awprot,
    input  logic [3:0]                 s_awqos,
    input  logic [3:0]                 s_awcache,
    input  logic [1:0]                 s_awlock,
    input  logic [3:0]                 s_awregion,
    input  logic [USER_WIDTH-1:0]      s_awuser,
    input  logic                       s_wvalid,
    output logic                       s_wready,
    input  logic [511:0]               s_wdata,
    input  logic [63:0]                s_wstrb,
    input  logic                       s_wlast,
    input  logic [USER_WIDTH-1:0]      s_wuser,
    output logic                       s_bvalid,
    input  logic                       s_bready,
    output logic [ID_WIDTH-1:0]        s_bid,
    output logic [1:0]                 s_bresp,
    output logic [USER_WIDTH-1:0]      s_buser,

    output logic                       m_awvalid,
    input  logic                       m_awready,
    output logic [ID_WIDTH-1:0]        m_awid,
    output logic [ADDR_WIDTH-1:0]      m_awaddr,
    output logic [LEN_WIDTH-1:0]       m_awlen,
    output logic [2:0]                 m_awsize,
    output logic [1:0]                 m_awburst,
    output logic [2:0]                 m_awprot,
    output logic [3:0]                 m_awqos,
    output logic [3:0]                 m_awcache,
    output logic [1:0]                 m_awlock,
    output logic [3:0]                 m_awregion,
    output logic [USER_WIDTH-1:0]      m_awuser,
    output logic                       m_wvalid,
    input  logic                       m_wready,
    output logic [511:0]               m_wdata,
    output logic [63:0]                m_wstrb,
    output logic                       m_wlast,
    output logic [USER_WIDTH-1:0]      m_wuser,
    input  logic                       m_bvalid,
    output logic                       m_bready,
    input  logic [ID_WIDTH-1:0]        m_bid,
    input  logic [1:0]                 m_bresp,
    input  logic [USER_WIDTH-1:0]      m_buser,

    input  logic                       scrub_request,
    input  logic                       scrub_epoch,
    output logic                       scrub_done,
    output logic                       scrub_ack_epoch
);
    logic rst_n_local;

    reset_sync u_rst_sync_local (
        .clk        (clk),
        .rst_n_async(rst_n),
        .rst_n_sync (rst_n_local)
    );

    // Keep lifecycle controls local to this writer before they fan out into
    // the distributed crypto and secure RAM datapath. The raw inputs remain
    // available for immediate upstream backpressure; all stateful cleanup
    // and datapath control consumes these registered copies.
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 8" *)
    logic keys_valid_local_q;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 8" *)
    logic session_valid_local_q;
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            keys_valid_local_q <= 1'b0;
            session_valid_local_q <= 1'b0;
        end else begin
            keys_valid_local_q <= keys_valid;
            session_valid_local_q <= session_valid;
        end
    end

    localparam int MAX_OUTPUT_WORDS = 8 + (MAX_RECORD_BYTES / 8) + 2;
    localparam int MAX_OUTPUT_LINES = MAX_RECORD_BYTES / 64 + 2;
    localparam int WORD_COUNT_WIDTH = $clog2(MAX_OUTPUT_WORDS + 1);
    localparam int LINE_COUNT_WIDTH = $clog2(MAX_OUTPUT_LINES + 1);
    localparam int LINE_ADDR_WIDTH = MAX_OUTPUT_LINES <= 1 ? 1 :
                                     $clog2(MAX_OUTPUT_LINES);
    localparam logic [1:0] AXI_OKAY = 2'b00;
    localparam logic [1:0] AXI_SLVERR = 2'b10;

    typedef enum logic [3:0] {
        WR_IDLE,
        WR_INPUT_W,
        WR_FEED_LINE,
        WR_INPUT_B,
        WR_WAIT_RESULT,
        WR_FETCH_LINE,
        WR_HAVE_LINE,
        WR_EMIT_AW,
        WR_EMIT_W,
        WR_WAIT_B,
        WR_FINAL_B
    } write_state_t;

    write_state_t state;

    logic record_active;
    logic [ADDR_WIDTH-1:0] record_base_addr;
    logic [LEN_WIDTH:0] record_line_index;
    logic [LEN_WIDTH:0] expected_lines;
    logic [WORD_COUNT_WIDTH-1:0] expected_words;

    logic [ID_WIDTH-1:0] record_awid;
    logic [2:0] record_awprot;
    logic [3:0] record_awqos;
    logic [3:0] record_awcache;
    logic [3:0] record_awregion;
    logic [USER_WIDTH-1:0] record_awuser;
    logic [USER_WIDTH-1:0] record_wuser;

    logic [ID_WIDTH-1:0] response_id;
    logic [USER_WIDTH-1:0] response_user;
    logic [1:0] response_code;
    logic line_format_error;

    logic [511:0] beat_data;
    logic beat_valid;
    logic [3:0] beat_lane_count;
    logic [2:0] beat_lane_index;
    logic input_line_final;

    logic [WORD_COUNT_WIDTH-1:0] output_word_count;
    logic [LINE_COUNT_WIDTH-1:0] output_line_count;
    logic [511:0] output_line_assemble;
    logic [2:0] output_line_lane;
    logic [LEN_WIDTH:0] emit_line_index;
    logic [511:0] m_wdata_hold;
    logic downstream_error;
    logic lifecycle_error_after_commit;
    logic precommit_abort_pending;
    logic clear_translator_error;
    logic restart_translator;
    logic writer_scrub_active;
    logic writer_scrub_pending;
    logic writer_scrub_done;
    logic writer_flush_active;
    logic writer_flush_wait;
    logic writer_flush_verify_pending;
    logic writer_flush_data_zero;
    logic [LINE_ADDR_WIDTH-1:0] writer_scrub_index;
    logic [LINE_COUNT_WIDTH-1:0] writer_scrub_limit;
    logic lifecycle_event_pending;
    logic lifecycle_dispatch_pending;
    logic lifecycle_event_is_revoke;
    logic lifecycle_cleanup_started;
    logic session_update_seen;
    logic session_revoke_seen;
    logic session_invalid_seen;
    logic keys_invalid_seen;
    logic downstream_aw_presented;
    logic scrub_event_captured;
    logic full_scrub_started;

    logic output_ram_wr_en;
    logic [LINE_ADDR_WIDTH-1:0] output_ram_wr_addr;
    logic [511:0] output_ram_wr_data;
    logic output_ram_rd_en;
    logic [LINE_ADDR_WIDTH-1:0] output_ram_rd_addr;
    logic [511:0] output_ram_rd_data;
    logic [511:0] output_line_commit_data;

    logic translator_in_valid, translator_in_ready;
    logic [63:0] translator_in_data;
    logic translator_out_valid, translator_out_ready;
    logic [63:0] translator_out_data;
    logic translator_record_done, translator_record_rejected;
    logic translator_fatal_error;
    logic translator_session_ready;
    logic translator_cleanup_done;
    logic output_capacity_available;

    wire scrub_pending = scrub_epoch != scrub_ack_epoch;
    wire local_close = scrub_request || scrub_pending;
    wire lifecycle_event_raw = session_update || session_revoke ||
                               !session_valid || !keys_valid ||
                               (scrub_pending && scrub_request);
    // Update/revoke are destination-domain pulses and must be captured on the
    // pulse edge; registering them first could miss a one-cycle event. The
    // level causes use local copies so they do not fan out into the datapath.
    wire lifecycle_update_capture = session_update &&
                                    !session_update_seen;
    wire lifecycle_revoke_capture =
        (session_revoke && !session_revoke_seen) ||
        (!session_valid && !session_invalid_seen) ||
        (!keys_valid && !keys_invalid_seen) ||
        (scrub_pending && scrub_request && !scrub_event_captured);
    wire translator_session_update = restart_translator ||
        (lifecycle_dispatch_pending && !lifecycle_event_is_revoke);
    wire translator_session_revoke = lifecycle_dispatch_pending &&
                                      lifecycle_event_is_revoke;
    wire aw_fire = s_awvalid && s_awready;
    wire w_fire = s_wvalid && s_wready;
    wire translator_in_fire = translator_in_valid && translator_in_ready;
    wire translator_out_fire = translator_out_valid && translator_out_ready;
    wire output_line_commit = translator_out_fire &&
                              (output_line_lane == 3'd7 ||
                               output_word_count + 1'b1 == expected_words);
    wire output_line_consume = state == WR_WAIT_B && m_bvalid && m_bready;
    wire translator_output_overrun = state == WR_WAIT_RESULT &&
        writer_scrub_done && !lifecycle_event_pending && translator_out_valid &&
        (output_word_count >= expected_words ||
         output_word_count >= WORD_COUNT_WIDTH'(MAX_OUTPUT_WORDS) ||
         output_line_count >= LINE_COUNT_WIDTH'(MAX_OUTPUT_LINES));
    wire final_input_lane = beat_lane_index + 3'd1 == beat_lane_count;
    wire [31:0] first_payload_bytes = s_wdata[287:256];
    wire first_length_valid = first_payload_bytes != 0 &&
                              first_payload_bytes <= MAX_RECORD_BYTES &&
                              first_payload_bytes[5:0] == 0;
    wire [LEN_WIDTH:0] first_expected_lines =
        (LEN_WIDTH+1)'(first_payload_bytes >> 6) + (LEN_WIDTH+1)'(2);
    wire [WORD_COUNT_WIDTH-1:0] first_expected_words =
        WORD_COUNT_WIDTH'(first_payload_bytes >> 3) + WORD_COUNT_WIDTH'(10);
    wire [ADDR_WIDTH-1:0] expected_input_address =
        record_base_addr + (ADDR_WIDTH'(record_line_index) << 6);
    wire single_line_aw_valid = s_awlen == 0 && s_awsize == 3'd6 &&
                                (s_awburst == 2'b00 || s_awburst == 2'b01) &&
                                s_awaddr[5:0] == 0 && s_awlock == 0;
    wire input_address_valid = !record_active ||
                               s_awaddr == expected_input_address;

    initial begin
        if (MAX_RECORD_BYTES < 64 || (MAX_RECORD_BYTES % 64) != 0)
            $error("MAX_RECORD_BYTES must be a positive multiple of 64");
    end

    assign crypto_session_ready = translator_session_ready &&
                                  state == WR_IDLE &&
                                  writer_scrub_done &&
                                  !precommit_abort_pending &&
                                  !lifecycle_event_raw &&
                                  !lifecycle_event_pending && !local_close;
    assign busy = record_active || state != WR_IDLE || writer_scrub_active ||
                  writer_scrub_pending || writer_flush_active;
    assign security_error = line_format_error || downstream_error ||
                            lifecycle_error_after_commit ||
                            translator_fatal_error ||
                            translator_error_status != 24'h0;

    // Each accepted AW owns exactly one following cache-line W transaction.
    assign s_awready = state == WR_IDLE && crypto_session_ready &&
                       !lifecycle_event_raw;
    assign s_wready = state == WR_INPUT_W;
    assign s_bvalid = state == WR_INPUT_B || state == WR_FINAL_B;
    assign s_bid = response_id;
    assign s_bresp = response_code;
    assign s_buser = response_user;

    assign translator_in_valid = state == WR_FEED_LINE && beat_valid &&
                                 !lifecycle_event_pending;
    assign translator_in_data = beat_data[beat_lane_index*64 +: 64];
    assign translator_out_ready = state == WR_WAIT_RESULT &&
                                  writer_scrub_done &&
                                  !lifecycle_event_pending &&
                                  output_capacity_available;

    // Predict capacity after this edge's transfer. This breaks the counter
    // comparison -> ready -> encrypt-state feedback path without accepting
    // a word beyond either the declared length or physical RAM capacity.
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local)
            output_capacity_available <= 1'b0;
        else
            output_capacity_available <=
                (output_word_count + WORD_COUNT_WIDTH'(translator_out_fire) <
                    WORD_COUNT_WIDTH'(MAX_OUTPUT_WORDS)) &&
                (output_word_count + WORD_COUNT_WIDTH'(translator_out_fire) <
                    expected_words) &&
                (output_line_count + LINE_COUNT_WIDTH'(output_line_commit) <
                    LINE_COUNT_WIDTH'(MAX_OUTPUT_LINES));
    end

    // Wide storage has its own small control cone. Format/error decisions
    // change the FSM; the following idle cycle erases discarded contents.
    // Scrub acknowledgement still requires all three registers to be zero.
    always_ff @(posedge clk or negedge rst_n_local) begin : writer_data_registers
        if (!rst_n_local) begin
            beat_data <= '0;
            output_line_assemble <= '0;
            m_wdata_hold <= '0;
        end else begin
            if (w_fire && !lifecycle_event_pending)
                beat_data <= s_wdata;
            else if (state != WR_FEED_LINE || lifecycle_event_pending ||
                     translator_fatal_error ||
                     (translator_in_fire && final_input_lane))
                beat_data <= '0;

            if (state != WR_WAIT_RESULT || lifecycle_event_pending)
                output_line_assemble <= '0;
            else if (translator_out_fire)
                output_line_assemble <= output_line_commit ? '0 :
                                        output_line_commit_data;

            if (state == WR_HAVE_LINE && !lifecycle_event_pending)
                m_wdata_hold <= output_ram_rd_data;
            else if (!((state == WR_EMIT_AW &&
                        (!lifecycle_event_pending || downstream_aw_presented)) ||
                       state == WR_EMIT_W ||
                       (state == WR_WAIT_B && !m_bvalid)))
                m_wdata_hold <= '0;
        end
    end

    // Device-memory commits preserve the R-Tile/mc_top single-line contract.
    assign m_awvalid = state == WR_EMIT_AW &&
        (LEN_WIDTH+1)'(output_line_count) == expected_lines &&
        (!lifecycle_event_pending || downstream_aw_presented);
    assign m_awid = record_awid;
    assign m_awaddr = record_base_addr + (ADDR_WIDTH'(emit_line_index) << 6);
    assign m_awlen = '0;
    assign m_awsize = 3'd6;
    assign m_awburst = 2'b00;
    assign m_awprot = record_awprot;
    assign m_awqos = record_awqos;
    assign m_awcache = record_awcache;
    assign m_awlock = '0;
    assign m_awregion = record_awregion;
    assign m_awuser = record_awuser;

    assign m_wdata = m_wdata_hold;
    assign m_wvalid = state == WR_EMIT_W;
    assign m_wlast = state == WR_EMIT_W;
    assign m_wstrb = emit_line_index + 1'b1 == expected_lines ?
                     64'h0000_0000_0000_ffff :
                     64'hffff_ffff_ffff_ffff;
    assign m_wuser = record_wuser;
    assign m_bready = state == WR_WAIT_B;

    always_comb begin
        output_line_commit_data = output_line_assemble;
        output_line_commit_data[output_line_lane*64 +: 64] =
            translator_out_data;
    end

    assign output_ram_wr_en = writer_scrub_active || output_line_consume ||
                              output_line_commit;
    assign output_ram_wr_addr = writer_scrub_active ? writer_scrub_index :
        (output_line_consume ? LINE_ADDR_WIDTH'(emit_line_index) :
                               LINE_ADDR_WIDTH'(output_line_count));
    assign output_ram_wr_data = writer_scrub_active || output_line_consume ?
                                512'h0 : output_line_commit_data;
    assign output_ram_rd_en = writer_flush_active ||
                              (state == WR_FETCH_LINE &&
                               !lifecycle_event_pending);
    assign output_ram_rd_addr = writer_flush_active ? '0 :
                                LINE_ADDR_WIDTH'(emit_line_index);

    cxltee_secure_sync_ram #(
        .WIDTH(512),
        .DEPTH(MAX_OUTPUT_LINES)
    ) u_output_line_ram (
        .clk(clk),
        .wr_en(output_ram_wr_en),
        .wr_addr(output_ram_wr_addr),
        .wr_data(output_ram_wr_data),
        .rd_en(output_ram_rd_en),
        .rd_addr(output_ram_rd_addr),
        .rd_data(output_ram_rd_data)
    );

    hdm_secure_record_translator #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) u_translator (
        .clk(clk), .rst_n(rst_n_local),
        .clear_error(clear_translator_error),
        .keys_valid(keys_valid_local_q), .k1_key(k1_key), .k2_key(k2_key),
        .session_valid(session_valid_local_q),
        .session_update(translator_session_update),
        .session_revoke(translator_session_revoke),
        .session_ready(translator_session_ready),
        .lifecycle_cleanup_done(translator_cleanup_done),
        .session_id(session_id), .epoch(epoch), .direction(direction),
        .stream_id(stream_id), .initial_sequence(initial_sequence),
        // This board path retains the legacy storage-record output profile.
        // Native output uses the separately qualified atomic slot wrapper.
        .native_context_valid(1'b0), .native_context_ready(),
        .native_nonce(96'h0), .native_context_generation(32'h0),
        .native_key_generation(32'h0), .native_reservation_id(64'h0),
        .native_context_length(16'h0),
        .in_valid(translator_in_valid), .in_ready(translator_in_ready),
        .in_data(translator_in_data),
        .out_valid(translator_out_valid), .out_ready(translator_out_ready),
        .out_data(translator_out_data), .record_done(translator_record_done),
        .record_rejected(translator_record_rejected),
        .fatal_error(translator_fatal_error),
        .error_status(translator_error_status)
    );

    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            state <= WR_IDLE;
            record_active <= 1'b0;
            record_base_addr <= '0;
            record_line_index <= '0;
            expected_lines <= '0;
            expected_words <= '0;
            record_awid <= '0;
            record_awprot <= '0;
            record_awqos <= '0;
            record_awcache <= '0;
            record_awregion <= '0;
            record_awuser <= '0;
            record_wuser <= '0;
            response_id <= '0;
            response_user <= '0;
            response_code <= AXI_SLVERR;
            line_format_error <= 1'b0;
            beat_valid <= 1'b0;
            beat_lane_count <= '0;
            beat_lane_index <= '0;
            input_line_final <= 1'b0;
            output_word_count <= '0;
            output_line_count <= '0;
            output_line_lane <= '0;
            emit_line_index <= '0;
            downstream_error <= 1'b0;
            lifecycle_error_after_commit <= 1'b0;
            precommit_abort_pending <= 1'b0;
            clear_translator_error <= 1'b0;
            restart_translator <= 1'b0;
            writer_scrub_active <= 1'b1;
            writer_scrub_pending <= 1'b0;
            writer_scrub_done <= 1'b0;
            writer_flush_active <= 1'b0;
            writer_flush_wait <= 1'b0;
            writer_flush_verify_pending <= 1'b0;
            writer_flush_data_zero <= 1'b0;
            writer_scrub_index <= '0;
            writer_scrub_limit <= LINE_COUNT_WIDTH'(MAX_OUTPUT_LINES);
            lifecycle_event_pending <= 1'b0;
            lifecycle_dispatch_pending <= 1'b0;
            lifecycle_event_is_revoke <= 1'b0;
            lifecycle_cleanup_started <= 1'b0;
            session_update_seen <= 1'b0;
            session_revoke_seen <= 1'b0;
            session_invalid_seen <= 1'b1;
            keys_invalid_seen <= 1'b1;
            downstream_aw_presented <= 1'b0;
            scrub_event_captured <= 1'b0;
            full_scrub_started <= 1'b0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            clear_translator_error <= 1'b0;
            restart_translator <= 1'b0;
            // Compact per-cause history preserves edges even when the
            // aggregate lifecycle OR never drops between unlike causes.
            session_update_seen <= session_update;
            session_revoke_seen <= session_revoke;
            session_invalid_seen <= !session_valid;
            keys_invalid_seen <= !keys_valid;
            if (!scrub_pending) begin
                scrub_event_captured <= 1'b0;
                full_scrub_started <= 1'b0;
            end else begin
                scrub_done <= 1'b0;
                if (scrub_request)
                    scrub_event_captured <= 1'b1;
            end

            // Remember whether AWVALID was already visible before a pending
            // event. Such a valid is an AXI obligation and must be retained;
            // merely reaching WR_EMIT_AW on the capture edge is still safely
            // cancellable before any downstream request is presented.
            if (state != WR_EMIT_AW)
                downstream_aw_presented <= 1'b0;
            else if (m_awvalid)
                downstream_aw_presented <= 1'b1;

            // Raw lifecycle inputs fan out only to the immediate public gates
            // above and this capture point. All cleanup work below consumes
            // the registered pending event. A held level therefore represents
            // one event and cannot reload a scrub counter.
            // Capture has priority over dispatch retirement and lifecycle
            // rearm. An event on the exact cycle an older event becomes clear
            // therefore cannot be overwritten by the clear.
            if (lifecycle_revoke_capture) begin
                lifecycle_event_pending <= 1'b1;
                lifecycle_event_is_revoke <= 1'b1;
                if (!lifecycle_event_pending ||
                    !lifecycle_event_is_revoke) begin
                    // Revoke upgrades a pending update and schedules a revoke
                    // even if the activating update is being dispatched on
                    // this same edge. Classification never downgrades.
                    lifecycle_dispatch_pending <= 1'b1;
                    if (writer_scrub_done && !writer_scrub_active &&
                        !writer_scrub_pending && !writer_flush_active)
                        lifecycle_cleanup_started <= 1'b0;
                end else if (lifecycle_dispatch_pending) begin
                    // The already-pending revoke pulse was consumed on this
                    // edge; another adjacent revoke-class cause is not a new
                    // scrub or dispatch.
                    lifecycle_dispatch_pending <= 1'b0;
                end
            end else if (lifecycle_update_capture) begin
                if (lifecycle_event_pending &&
                    lifecycle_event_is_revoke) begin
                    // Never reactivate or downgrade an unretired revoke. If
                    // its one-cycle dispatch is live, retire that pulse while
                    // dropping this update fail-closed.
                    if (lifecycle_dispatch_pending)
                        lifecycle_dispatch_pending <= 1'b0;
                end else begin
                    lifecycle_event_pending <= 1'b1;
                    lifecycle_dispatch_pending <= 1'b1;
                    lifecycle_event_is_revoke <= 1'b0;
                    if (writer_scrub_done && !writer_scrub_active &&
                        !writer_scrub_pending && !writer_flush_active)
                        lifecycle_cleanup_started <= 1'b0;
                end
            end else if (lifecycle_dispatch_pending) begin
                lifecycle_dispatch_pending <= 1'b0;
            end else if (lifecycle_event_pending && !lifecycle_event_raw &&
                state == WR_IDLE && !record_active &&
                !precommit_abort_pending && !writer_scrub_active &&
                !writer_scrub_pending && !writer_flush_active &&
                lifecycle_cleanup_started && writer_scrub_done &&
                ((lifecycle_event_is_revoke && translator_cleanup_done) ||
                 (!lifecycle_event_is_revoke &&
                  translator_session_ready))) begin
                lifecycle_event_pending <= 1'b0;
                lifecycle_event_is_revoke <= 1'b0;
                lifecycle_cleanup_started <= 1'b0;
            end

            if (writer_scrub_active) begin
                if (LINE_COUNT_WIDTH'(writer_scrub_index) + 1'b1 >=
                    writer_scrub_limit) begin
                    writer_scrub_active <= 1'b0;
                    writer_flush_active <= 1'b1;
                    writer_flush_wait <= 1'b0;
                    writer_scrub_index <= '0;
                    writer_scrub_limit <= '0;
                end else begin
                    writer_scrub_index <= writer_scrub_index + 1'b1;
                end
            end

            // The inferred synchronous RAM intentionally has no reset on its
            // registered read port. Once backing storage is known erased,
            // read zeroized line zero and wait one extra cycle before
            // sampling rd_data. The sampled proof is registered separately
            // before acknowledging the scrub, keeping the 512-bit zero test
            // out of the teardown acknowledgement timing cone.
            if (writer_flush_active) begin
                if (writer_flush_wait) begin
                    writer_flush_active <= 1'b0;
                    writer_flush_wait <= 1'b0;
                    writer_flush_data_zero <= output_ram_rd_data == '0;
                    writer_flush_verify_pending <= 1'b1;
                end else begin
                    writer_flush_wait <= 1'b1;
                end
            end else if (writer_flush_verify_pending) begin
                writer_flush_verify_pending <= 1'b0;
                // A nonzero readback leaves the writer fail-closed until a
                // fresh scrub request; it can never acknowledge uncleared
                // plaintext/ciphertext storage.
                writer_scrub_done <= writer_flush_data_zero;
            end

            if (translator_out_fire) begin
                output_word_count <= output_word_count + 1'b1;
                if (output_line_commit) begin
                    output_line_count <= output_line_count + 1'b1;
                    output_line_lane <= '0;
                end else begin
                    output_line_lane <= output_line_lane + 1'b1;
                end
            end

            // An accepted upstream AW owns one W and one B. A lifecycle event
            // may revoke the record/context immediately, but the writer must
            // retain and drain that protocol obligation without forwarding the
            // owed W into a replacement translator session.
            if (lifecycle_event_pending &&
                (state == WR_INPUT_W || state == WR_INPUT_B)) begin
                if (!lifecycle_cleanup_started) begin
                    lifecycle_cleanup_started <= 1'b1;
                    precommit_abort_pending <= 1'b1;
                // Before BVALID is presented, the aborted transaction may be
                // converted to SLVERR. Once WR_INPUT_B has exposed BVALID, the
                // visible BID/BRESP/BUSER payload is an AXI obligation and
                // must remain unchanged until accepted.
                    if (state == WR_INPUT_W)
                        response_code <= AXI_SLVERR;
                    line_format_error <= 1'b1;
                    record_active <= 1'b0;
                    record_line_index <= '0;
                    expected_lines <= '0;
                    expected_words <= '0;
                    beat_valid <= 1'b0;
                    beat_lane_index <= '0;
                    output_word_count <= '0;
                    output_line_count <= '0;
                    output_line_lane <= '0;
                    clear_translator_error <= 1'b1;
                    writer_scrub_index <= '0;
                    writer_scrub_limit <= output_line_count;
                    writer_scrub_active <= output_line_count != 0;
                    writer_flush_active <= output_line_count == 0;
                    writer_flush_wait <= 1'b0;
                    writer_scrub_done <= 1'b0;
                end

                if (state == WR_INPUT_W && w_fire) begin
                    response_user <= s_wuser;
                    record_wuser <= s_wuser;
                    state <= WR_INPUT_B;
                end else if (state == WR_INPUT_B && s_bready) begin
                    // Retire the already-present response with its original
                    // stable payload while discarding the old record context.
                    precommit_abort_pending <= 1'b0;
                    line_format_error <= 1'b0;
                    response_code <= AXI_OKAY;
                    state <= WR_IDLE;
                end

            // Idle events still own a writer-side cleanup operation. A
            // zero-depth scrub flushes the synchronous RAM read register and
            // produces exactly one local completion acknowledgement.
            end else if (lifecycle_event_pending &&
                         !lifecycle_cleanup_started &&
                         state == WR_IDLE && !record_active &&
                         !writer_scrub_active && !writer_scrub_pending &&
                         !writer_flush_active) begin
                lifecycle_cleanup_started <= 1'b1;
                writer_scrub_index <= '0;
                writer_scrub_limit <= '0;
                writer_scrub_active <= 1'b0;
                writer_flush_active <= 1'b1;
                writer_flush_wait <= 1'b0;
                writer_scrub_done <= 1'b0;
            // No upstream transaction is outstanding between cache lines, so
            // a lifecycle change can discard a partial record immediately.
            end else if (lifecycle_event_pending &&
                         !lifecycle_cleanup_started &&
                         state == WR_IDLE && record_active) begin
                lifecycle_cleanup_started <= 1'b1;
                record_active <= 1'b0;
                record_line_index <= '0;
                expected_lines <= '0;
                expected_words <= '0;
                beat_valid <= 1'b0;
                output_word_count <= '0;
                output_line_count <= '0;
                output_line_lane <= '0;
                clear_translator_error <= 1'b1;
                writer_scrub_index <= '0;
                writer_scrub_limit <= output_line_count;
                writer_scrub_active <= output_line_count != 0;
                writer_flush_active <= output_line_count == 0;
                writer_flush_wait <= 1'b0;
                writer_scrub_done <= 1'b0;
            end else if (lifecycle_event_pending &&
                         !lifecycle_cleanup_started &&
                         state == WR_FEED_LINE) begin
                lifecycle_cleanup_started <= 1'b1;
                beat_valid <= 1'b0;
                line_format_error <= 1'b1;
                response_code <= AXI_SLVERR;
                record_active <= 1'b0;
                record_line_index <= '0;
                expected_lines <= '0;
                expected_words <= '0;
                output_word_count <= '0;
                output_line_count <= '0;
                output_line_lane <= '0;
                clear_translator_error <= 1'b1;
                writer_scrub_index <= '0;
                writer_scrub_limit <= output_line_count;
                writer_scrub_active <= output_line_count != 0;
                writer_flush_active <= output_line_count == 0;
                writer_flush_wait <= 1'b0;
                writer_scrub_done <= 1'b0;
                state <= WR_INPUT_B;
            end else if (lifecycle_event_pending &&
                         !lifecycle_cleanup_started &&
                         state == WR_WAIT_RESULT) begin
                lifecycle_cleanup_started <= 1'b1;
                response_code <= AXI_SLVERR;
                record_active <= 1'b0;
                output_word_count <= '0;
                output_line_count <= '0;
                output_line_lane <= '0;
                clear_translator_error <= 1'b1;
                writer_scrub_index <= '0;
                writer_scrub_limit <= output_line_count;
                writer_scrub_active <= output_line_count != 0;
                writer_flush_active <= output_line_count == 0;
                writer_flush_wait <= 1'b0;
                writer_scrub_done <= 1'b0;
                state <= WR_FINAL_B;
            end else if (lifecycle_event_pending &&
                         !lifecycle_cleanup_started &&
                         (state == WR_FETCH_LINE ||
                          state == WR_HAVE_LINE ||
                          (state == WR_EMIT_AW &&
                           !downstream_aw_presented))) begin
                lifecycle_cleanup_started <= 1'b1;
                response_code <= AXI_SLVERR;
                record_active <= 1'b0;
                output_word_count <= '0;
                output_line_count <= '0;
                output_line_lane <= '0;
                clear_translator_error <= 1'b1;
                writer_scrub_index <= '0;
                writer_scrub_limit <= output_line_count;
                writer_scrub_active <= output_line_count != 0;
                writer_flush_active <= output_line_count == 0;
                writer_flush_wait <= 1'b0;
                writer_scrub_done <= 1'b0;
                state <= WR_FINAL_B;
            end else begin
                if (lifecycle_event_pending &&
                    !lifecycle_cleanup_started &&
                    (state == WR_EMIT_AW || state == WR_EMIT_W ||
                     state == WR_WAIT_B)) begin
                    // AWVALID has become an irrevocable downstream
                    // obligation. Finish this AW/W/B, fail the operation, and
                    // suppress all later output lines before scrubbing.
                    lifecycle_error_after_commit <= 1'b1;
                    writer_scrub_pending <= 1'b1;
                    writer_scrub_done <= 1'b0;
                    lifecycle_cleanup_started <= 1'b1;
                end

                case (state)
                    WR_IDLE: begin
                        line_format_error <= 1'b0;
                        response_code <= AXI_OKAY;
                        lifecycle_error_after_commit <= 1'b0;
                        if (aw_fire) begin
                            response_id <= s_awid;
                            response_user <= s_awuser;
                            line_format_error <= !single_line_aw_valid ||
                                                 !input_address_valid;
                            if (!record_active && single_line_aw_valid) begin
                                record_active <= 1'b1;
                                record_base_addr <= s_awaddr;
                                record_line_index <= '0;
                                expected_lines <= '0;
                                expected_words <= '0;
                                output_word_count <= '0;
                                output_line_count <= '0;
                                output_line_lane <= '0;
                                downstream_error <= 1'b0;
                                record_awid <= s_awid;
                                record_awprot <= s_awprot;
                                record_awqos <= s_awqos;
                                record_awcache <= s_awcache;
                                record_awregion <= s_awregion;
                                record_awuser <= s_awuser;
                            end
                            state <= WR_INPUT_W;
                        end
                    end

                    WR_INPUT_W: begin
                        if (w_fire) begin
                            response_user <= s_wuser;
                            record_wuser <= s_wuser;
                            if (precommit_abort_pending) begin
                                response_code <= AXI_SLVERR;
                                line_format_error <= 1'b1;
                                record_active <= 1'b0;
                                record_line_index <= '0;
                                expected_lines <= '0;
                                expected_words <= '0;
                                beat_valid <= 1'b0;
                                clear_translator_error <= 1'b1;
                                state <= WR_INPUT_B;
                            end else if (line_format_error ||
                                lifecycle_event_pending ||
                                !s_wlast) begin
                                line_format_error <= 1'b1;
                                response_code <= AXI_SLVERR;
                                record_active <= 1'b0;
                                record_line_index <= '0;
                                expected_lines <= '0;
                                expected_words <= '0;
                                restart_translator <=
                                    !lifecycle_event_pending;
                                clear_translator_error <= 1'b1;
                                writer_scrub_index <= '0;
                                writer_scrub_limit <= output_line_count;
                                writer_scrub_active <= output_line_count != 0;
                                writer_flush_active <= output_line_count == 0;
                                writer_flush_wait <= 1'b0;
                                writer_scrub_done <= 1'b0;
                                output_word_count <= '0;
                                output_line_count <= '0;
                                output_line_lane <= '0;
                                state <= WR_INPUT_B;
                            end else if (record_line_index == 0) begin
                                if (!first_length_valid ||
                                    s_wstrb != 64'hffff_ffff_ffff_ffff) begin
                                    line_format_error <= 1'b1;
                                    response_code <= AXI_SLVERR;
                                    record_active <= 1'b0;
                                    restart_translator <= 1'b1;
                                    clear_translator_error <= 1'b1;
                                    writer_scrub_index <= '0;
                                    writer_scrub_limit <= output_line_count;
                                    writer_scrub_active <=
                                        output_line_count != 0;
                                    writer_flush_active <=
                                        output_line_count == 0;
                                    writer_flush_wait <= 1'b0;
                                    writer_scrub_done <= 1'b0;
                                    output_word_count <= '0;
                                    output_line_count <= '0;
                                    output_line_lane <= '0;
                                    state <= WR_INPUT_B;
                                end else begin
                                    expected_lines <= first_expected_lines;
                                    expected_words <= first_expected_words;
                                    beat_valid <= 1'b1;
                                    beat_lane_count <= 4'd8;
                                    beat_lane_index <= '0;
                                    input_line_final <= 1'b0;
                                    state <= WR_FEED_LINE;
                                end
                            end else if (record_line_index + 1'b1 ==
                                         expected_lines) begin
                                if (s_wstrb != 64'h0000_0000_0000_ffff) begin
                                    line_format_error <= 1'b1;
                                    response_code <= AXI_SLVERR;
                                    record_active <= 1'b0;
                                    restart_translator <= 1'b1;
                                    clear_translator_error <= 1'b1;
                                    writer_scrub_index <= '0;
                                    writer_scrub_limit <= output_line_count;
                                    writer_scrub_active <=
                                        output_line_count != 0;
                                    writer_flush_active <=
                                        output_line_count == 0;
                                    writer_flush_wait <= 1'b0;
                                    writer_scrub_done <= 1'b0;
                                    output_word_count <= '0;
                                    output_line_count <= '0;
                                    output_line_lane <= '0;
                                    state <= WR_INPUT_B;
                                end else begin
                                    beat_valid <= 1'b1;
                                    beat_lane_count <= 4'd2;
                                    beat_lane_index <= '0;
                                    input_line_final <= 1'b1;
                                    state <= WR_FEED_LINE;
                                end
                            end else if (record_line_index + 1'b1 <
                                         expected_lines &&
                                         s_wstrb ==
                                         64'hffff_ffff_ffff_ffff) begin
                                beat_valid <= 1'b1;
                                beat_lane_count <= 4'd8;
                                beat_lane_index <= '0;
                                input_line_final <= 1'b0;
                                state <= WR_FEED_LINE;
                            end else begin
                                line_format_error <= 1'b1;
                                response_code <= AXI_SLVERR;
                                record_active <= 1'b0;
                                restart_translator <= 1'b1;
                                clear_translator_error <= 1'b1;
                                writer_scrub_index <= '0;
                                writer_scrub_limit <= output_line_count;
                                writer_scrub_active <= output_line_count != 0;
                                writer_flush_active <= output_line_count == 0;
                                writer_flush_wait <= 1'b0;
                                writer_scrub_done <= 1'b0;
                                output_word_count <= '0;
                                output_line_count <= '0;
                                output_line_lane <= '0;
                                state <= WR_INPUT_B;
                            end
                        end
                    end

                    WR_FEED_LINE: begin
                        if (translator_fatal_error) begin
                            beat_valid <= 1'b0;
                            line_format_error <= 1'b1;
                            response_code <= AXI_SLVERR;
                            record_active <= 1'b0;
                            restart_translator <= 1'b1;
                            clear_translator_error <= 1'b1;
                            writer_scrub_index <= '0;
                            writer_scrub_limit <= output_line_count;
                            writer_scrub_active <= output_line_count != 0;
                            writer_flush_active <= output_line_count == 0;
                            writer_flush_wait <= 1'b0;
                            writer_scrub_done <= 1'b0;
                            output_word_count <= '0;
                            output_line_count <= '0;
                            output_line_lane <= '0;
                            state <= WR_INPUT_B;
                        end else if (translator_in_fire) begin
                            if (final_input_lane) begin
                                beat_valid <= 1'b0;
                                beat_lane_index <= '0;
                                if (input_line_final) begin
                                    state <= WR_WAIT_RESULT;
                                end else begin
                                    record_line_index <=
                                        record_line_index + 1'b1;
                                    response_code <= AXI_OKAY;
                                    state <= WR_INPUT_B;
                                end
                            end else begin
                                beat_lane_index <= beat_lane_index + 1'b1;
                            end
                        end
                    end

                    WR_INPUT_B: begin
                        if (s_bready) begin
                            precommit_abort_pending <= 1'b0;
                            if (precommit_abort_pending) begin
                                record_active <= 1'b0;
                                record_line_index <= '0;
                                expected_lines <= '0;
                                expected_words <= '0;
                            end
                            line_format_error <= 1'b0;
                            response_code <= AXI_OKAY;
                            state <= WR_IDLE;
                        end
                    end

                    WR_WAIT_RESULT: begin
                        if (translator_record_rejected ||
                            translator_fatal_error ||
                            translator_output_overrun) begin
                            response_code <= AXI_SLVERR;
                            record_active <= 1'b0;
                            record_line_index <= '0;
                            expected_lines <= '0;
                            expected_words <= '0;
                            output_word_count <= '0;
                            output_line_count <= '0;
                            output_line_lane <= '0;
                            clear_translator_error <= 1'b1;
                            writer_scrub_index <= '0;
                            writer_scrub_limit <= output_line_count;
                            writer_scrub_active <= output_line_count != 0;
                            writer_flush_active <= output_line_count == 0;
                            writer_flush_wait <= 1'b0;
                            writer_scrub_done <= 1'b0;
                            state <= WR_FINAL_B;
                        end else if (translator_record_done) begin
                            if (output_word_count != expected_words ||
                                (LEN_WIDTH+1)'(output_line_count) !=
                                    expected_lines ||
                                expected_lines == 0 ||
                                expected_lines >
                                    (LEN_WIDTH+1)'(MAX_OUTPUT_LINES) ||
                                expected_words[2:0] != 3'd2 ||
                                output_line_lane != 0) begin
                                response_code <= AXI_SLVERR;
                                record_active <= 1'b0;
                                output_word_count <= '0;
                                output_line_count <= '0;
                                output_line_lane <= '0;
                                clear_translator_error <= 1'b1;
                                writer_scrub_index <= '0;
                                writer_scrub_limit <= output_line_count;
                                writer_scrub_active <= output_line_count != 0;
                                writer_flush_active <=
                                    output_line_count == 0;
                                writer_flush_wait <= 1'b0;
                                writer_scrub_done <= 1'b0;
                                state <= WR_FINAL_B;
                            end else begin
                                emit_line_index <= '0;
                                downstream_error <= 1'b0;
                                state <= WR_FETCH_LINE;
                            end
                        end
                    end

                    WR_FETCH_LINE: begin
                        state <= WR_HAVE_LINE;
                    end

                    WR_HAVE_LINE: begin
                        state <= WR_EMIT_AW;
                    end

                    WR_EMIT_AW: begin
                        if (m_awvalid && m_awready)
                            state <= WR_EMIT_W;
                    end

                    WR_EMIT_W: begin
                        if (m_wvalid && m_wready)
                            state <= WR_WAIT_B;
                    end

                    WR_WAIT_B: begin
                        if (m_bvalid && m_bready) begin
                            if (m_bresp != AXI_OKAY ||
                                lifecycle_error_after_commit ||
                                lifecycle_event_pending)
                                downstream_error <= 1'b1;
                            if (lifecycle_error_after_commit ||
                                lifecycle_event_pending) begin
                                response_code <= AXI_SLVERR;
                                record_active <= 1'b0;
                                writer_scrub_pending <= 1'b1;
                                writer_scrub_done <= 1'b0;
                                state <= WR_FINAL_B;
                            end else if (emit_line_index + 1'b1 ==
                                         expected_lines) begin
                                response_code <=
                                    (downstream_error ||
                                     lifecycle_error_after_commit ||
                                     m_bresp != AXI_OKAY) ?
                                    AXI_SLVERR : AXI_OKAY;
                                record_active <= 1'b0;
                                writer_flush_active <= 1'b1;
                                writer_flush_wait <= 1'b0;
                                writer_scrub_done <= 1'b0;
                                state <= WR_FINAL_B;
                            end else begin
                                emit_line_index <= emit_line_index + 1'b1;
                                state <= WR_FETCH_LINE;
                            end
                        end
                    end

                    WR_FINAL_B: begin
                        if (s_bready) begin
                            record_active <= 1'b0;
                            record_line_index <= '0;
                            expected_lines <= '0;
                            expected_words <= '0;
                            output_word_count <= '0;
                            output_line_count <= '0;
                            output_line_lane <= '0;
                            emit_line_index <= '0;
                            downstream_error <= 1'b0;
                            lifecycle_error_after_commit <= 1'b0;
                            clear_translator_error <= 1'b1;
                            response_code <= AXI_OKAY;
                            if (writer_scrub_pending) begin
                                writer_scrub_pending <= 1'b0;
                                writer_scrub_index <= '0;
                                writer_scrub_limit <= output_line_count;
                                writer_scrub_active <= output_line_count != 0;
                                writer_flush_active <=
                                    output_line_count == 0;
                                writer_flush_wait <= 1'b0;
                                writer_scrub_done <= 1'b0;
                                output_word_count <= '0;
                                output_line_count <= '0;
                            end
                            state <= WR_IDLE;
                        end
                    end

                    default: begin
                        response_code <= AXI_SLVERR;
                        record_active <= 1'b0;
                        restart_translator <= 1'b1;
                        clear_translator_error <= 1'b1;
                        writer_scrub_index <= '0;
                        writer_scrub_limit <= output_line_count;
                        writer_scrub_active <= output_line_count != 0;
                        writer_flush_active <= output_line_count == 0;
                        writer_flush_wait <= 1'b0;
                        writer_scrub_done <= 1'b0;
                        output_word_count <= '0;
                        output_line_count <= '0;
                        output_line_lane <= '0;
                        state <= WR_FINAL_B;
                    end
                endcase
            end

            // An explicit teardown scrubs the complete physical writer RAM,
            // not merely the lines occupied by the current record.  Start
            // this final pass only after every accepted upstream/downstream
            // AXI obligation and the translator revoke have retired.
            if (scrub_pending && scrub_request && scrub_event_captured &&
                !full_scrub_started && lifecycle_cleanup_started &&
                translator_cleanup_done && state == WR_IDLE &&
                !record_active && !precommit_abort_pending &&
                !writer_scrub_active && !writer_scrub_pending &&
                !writer_flush_active && writer_scrub_done &&
                !lifecycle_dispatch_pending) begin
                full_scrub_started <= 1'b1;
                writer_scrub_index <= '0;
                writer_scrub_limit <= LINE_COUNT_WIDTH'(MAX_OUTPUT_LINES);
                writer_scrub_active <= 1'b1;
                writer_scrub_pending <= 1'b0;
                writer_flush_active <= 1'b0;
                writer_flush_wait <= 1'b0;
                writer_scrub_done <= 1'b0;

                record_base_addr <= '0;
                record_line_index <= '0;
                expected_lines <= '0;
                expected_words <= '0;
                record_awid <= '0;
                record_awprot <= '0;
                record_awqos <= '0;
                record_awcache <= '0;
                record_awregion <= '0;
                record_awuser <= '0;
                record_wuser <= '0;
                response_id <= '0;
                response_user <= '0;
                response_code <= AXI_OKAY;
                line_format_error <= 1'b0;
                beat_valid <= 1'b0;
                beat_lane_count <= '0;
                beat_lane_index <= '0;
                input_line_final <= 1'b0;
                output_word_count <= '0;
                output_line_count <= '0;
                output_line_lane <= '0;
                emit_line_index <= '0;
                downstream_error <= 1'b0;
                lifecycle_error_after_commit <= 1'b0;
                downstream_aw_presented <= 1'b0;
            end else if (scrub_pending && scrub_request &&
                full_scrub_started && writer_scrub_done &&
                translator_cleanup_done && state == WR_IDLE &&
                !record_active && !beat_valid && !precommit_abort_pending &&
                !writer_scrub_active && !writer_scrub_pending &&
                !writer_flush_active && !writer_flush_verify_pending &&
                writer_scrub_done && !lifecycle_dispatch_pending &&
                !m_awvalid && !m_wvalid && !m_bready && !s_bvalid &&
                beat_data == '0 && output_line_assemble == '0 &&
                m_wdata_hold == '0) begin
                scrub_ack_epoch <= scrub_epoch;
                scrub_done <= 1'b1;
            end
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge clk) m_awvalid |->
        state == WR_EMIT_AW && output_word_count == expected_words &&
        (LEN_WIDTH+1)'(output_line_count) == expected_lines &&
        m_awlen == 0);
    assert property (@(posedge clk)
        m_awvalid |->
        (LEN_WIDTH+1)'(output_line_count) == expected_lines);
    assert property (@(posedge clk) m_wvalid |->
        state == WR_EMIT_W && m_wlast);
    assert property (@(posedge clk) state == WR_FEED_LINE |->
        !m_awvalid && !m_wvalid);
    assert property (@(posedge clk) translator_record_rejected |->
        !m_awvalid);
    assert property (@(posedge clk) disable iff (!rst_n_local)
        m_awvalid && !m_awready |=>
        m_awvalid && $stable({m_awid, m_awaddr, m_awlen, m_awsize,
                             m_awburst, m_awprot, m_awqos, m_awcache,
                             m_awlock, m_awregion, m_awuser}));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        m_wvalid && !m_wready |=>
        m_wvalid && $stable({m_wdata, m_wstrb, m_wlast, m_wuser}));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        s_bvalid && !s_bready |=>
        s_bvalid && $stable({s_bid, s_bresp, s_buser}));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        !(output_ram_rd_en && output_ram_wr_en));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        output_ram_rd_en |->
        {1'b0, output_ram_rd_addr} <
            (LINE_ADDR_WIDTH+1)'(MAX_OUTPUT_LINES));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        output_ram_wr_en |->
        {1'b0, output_ram_wr_addr} <
            (LINE_ADDR_WIDTH+1)'(MAX_OUTPUT_LINES));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        output_line_count <= LINE_COUNT_WIDTH'(MAX_OUTPUT_LINES));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        writer_scrub_limit <= LINE_COUNT_WIDTH'(MAX_OUTPUT_LINES));
    assert property (@(posedge clk) disable iff (!rst_n_local)
        crypto_session_ready |->
        state == WR_IDLE && writer_scrub_done && !writer_flush_active);
    assert property (@(posedge clk) disable iff (!rst_n_local)
        scrub_done && scrub_ack_epoch == scrub_epoch && scrub_request |->
        // The in-progress marker retires after acknowledgement. Require it
        // when the acknowledged epoch changes, then retain the clean-state
        // checks for every remaining cycle of a held scrub request.
        ($stable(scrub_ack_epoch) || full_scrub_started) &&
        writer_scrub_done && translator_cleanup_done &&
        state == WR_IDLE && !record_active && !beat_valid &&
        !writer_scrub_active && !writer_scrub_pending &&
        !writer_flush_active && !writer_flush_verify_pending &&
        writer_scrub_done && !m_awvalid && !m_wvalid && !m_bready &&
        !s_bvalid && beat_data == '0 && output_line_assemble == '0 &&
        m_wdata_hold == '0);
`endif

endmodule
