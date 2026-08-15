`timescale 1ns/1ps

// R-Tile integration contract: host CXL.mem writes arrive as independent
// 64-byte AXI transactions (AWLEN=0, WLAST=1).  The secure writer must
// assemble a complete record across those transactions, acknowledge only
// on-die buffering for intermediate lines, and withhold the final response
// until authentication, K1->K2 translation, and DDR commit complete.
module tb_cxltee_hdm_record_axi_writer_cacheline;
    localparam int MAX_RECORD_BYTES = 4096;
    localparam logic [255:0] K1 =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
    localparam logic [255:0] K2 =
        256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
    localparam logic [51:0] RECORD_BASE = 52'h4000;

    logic clk = 0;
    always #2 clk = ~clk;

    logic rst_n;
    logic keys_valid, session_valid, session_update, session_revoke;
    logic crypto_session_ready, busy, security_error;
    logic [255:0] k1_key, k2_key;
    logic [63:0] session_id, initial_sequence;
    logic [31:0] epoch;
    logic direction;
    logic [15:0] stream_id;
    logic [23:0] translator_error_status;

    logic s_awvalid, s_awready;
    logic [7:0] s_awid;
    logic [51:0] s_awaddr;
    logic [9:0] s_awlen;
    logic [2:0] s_awsize;
    logic [1:0] s_awburst;
    logic [2:0] s_awprot;
    logic [3:0] s_awqos, s_awcache;
    logic [1:0] s_awlock;
    logic [3:0] s_awregion;
    logic s_awuser;
    logic s_wvalid, s_wready;
    logic [511:0] s_wdata;
    logic [63:0] s_wstrb;
    logic s_wlast, s_wuser;
    logic s_bvalid, s_bready;
    logic [7:0] s_bid;
    logic [1:0] s_bresp;
    logic s_buser;

    logic m_awvalid, m_awready;
    logic [7:0] m_awid;
    logic [51:0] m_awaddr;
    logic [9:0] m_awlen;
    logic [2:0] m_awsize;
    logic [1:0] m_awburst;
    logic [2:0] m_awprot;
    logic [3:0] m_awqos, m_awcache;
    logic [1:0] m_awlock;
    logic [3:0] m_awregion;
    logic m_awuser;
    logic m_wvalid, m_wready;
    logic [511:0] m_wdata;
    logic [63:0] m_wstrb;
    logic m_wlast, m_wuser;
    logic m_bvalid, m_bready;
    logic [7:0] m_bid;
    logic [1:0] m_bresp;
    logic m_buser;

    cxltee_hdm_record_axi_writer #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) dut (.*);

    logic [63:0] input_record [0:17];
    logic [63:0] expected_record [0:17];
    logic [63:0] captured_record [0:23];
    logic [51:0] downstream_address;
    int downstream_aw_count, downstream_w_count, translator_feed_count;
    int errors;

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    task automatic pulse_session_update;
        int timeout;
        @(negedge clk); session_valid = 1; session_update = 1;
        @(posedge clk); @(negedge clk); session_update = 0;
        timeout = 0;
        while (!crypto_session_ready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!crypto_session_ready)
            $fatal(1, "session update readiness timeout");
    endtask

    task automatic send_cacheline(
        input int line,
        input logic [511:0] data,
        input logic [63:0] strb,
        input logic [1:0] expected_resp
    );
        int timeout;
        @(negedge clk);
        s_awaddr = RECORD_BASE + (line * 64);
        s_awlen = 0;
        s_awsize = 6;
        s_awburst = 0;
        s_awlock = 0;
        s_awvalid = 1;
        timeout = 0;
        while (!s_awready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_awready)
            $fatal(1, "AW readiness timeout on cache line %0d", line);
        @(posedge clk); @(negedge clk); s_awvalid = 0;

        s_wdata = data;
        s_wstrb = strb;
        s_wlast = 1;
        s_wvalid = 1;
        timeout = 0;
        while (!s_wready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_wready)
            $fatal(1, "W readiness timeout on cache line %0d", line);
        @(posedge clk); @(negedge clk); s_wvalid = 0;

        timeout = 0;
        while (!s_bvalid && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_bvalid)
            $fatal(1, "B response timeout on cache line %0d", line);
        check($sformatf("cache line %0d response", line),
              s_bresp == expected_resp);
        @(posedge clk);
    endtask

    task automatic accept_aw_only(input int line);
        int timeout;
        begin
            @(negedge clk);
            s_awaddr = RECORD_BASE + (line * 64);
            s_awlen = 0;
            s_awsize = 6;
            s_awburst = 0;
            s_awlock = 0;
            s_awvalid = 1;
            timeout = 0;
            while (!s_awready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_awready)
                $fatal(1, "AW-only readiness timeout on line %0d", line);
            @(posedge clk);
            @(negedge clk);
            s_awvalid = 0;
        end
    endtask

    task automatic send_w_only(
        input logic [511:0] data,
        input logic [63:0] strb
    );
        int timeout;
        begin
            @(negedge clk);
            s_wdata = data;
            s_wstrb = strb;
            s_wlast = 1;
            s_wvalid = 1;
            timeout = 0;
            while (!s_wready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_wready)
                $fatal(1, "owed W drain timeout");
            @(posedge clk);
            @(negedge clk);
            s_wvalid = 0;
        end
    endtask

    task automatic send_max_partial_record;
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[lane];
        line[4*64 +: 64] = 64'(MAX_RECORD_BYTES);
        send_cacheline(0, line, 64'hffff_ffff_ffff_ffff, 2'b00);

        for (int payload_line = 0;
             payload_line < MAX_RECORD_BYTES / 64;
             payload_line++) begin
            for (int lane = 0; lane < 8; lane++)
                line[lane*64 +: 64] =
                    64'hc1f3_0000_0000_0000 |
                    (64'(payload_line * 8) + 64'(lane));
            send_cacheline(payload_line + 1, line,
                           64'hffff_ffff_ffff_ffff, 2'b00);
        end
    endtask

    task automatic send_record(input logic corrupt_tag);
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[lane];
        send_cacheline(0, line, 64'hffff_ffff_ffff_ffff, 2'b00);

        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[8+lane];
        send_cacheline(1, line, 64'hffff_ffff_ffff_ffff, 2'b00);

        line = '0;
        line[63:0] = input_record[16] ^ (corrupt_tag ? 64'h1 : 64'h0);
        line[127:64] = input_record[17];
        send_cacheline(2, line, 64'h0000_0000_0000_ffff,
                       corrupt_tag ? 2'b10 : 2'b00);
    endtask

    task automatic send_final_tag_without_waiting_for_b;
        logic [511:0] line;
        int timeout;
        line = '0;
        line[63:0] = input_record[16];
        line[127:64] = input_record[17];

        @(negedge clk);
        s_awaddr = RECORD_BASE + 52'(2 * 64);
        s_awlen = 0;
        s_awsize = 6;
        s_awburst = 0;
        s_awlock = 0;
        s_awvalid = 1;
        timeout = 0;
        while (!s_awready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_awready)
            $fatal(1, "AW readiness timeout on stalled-output tag line");
        @(posedge clk); @(negedge clk); s_awvalid = 0;

        s_wdata = line;
        s_wstrb = 64'h0000_0000_0000_ffff;
        s_wlast = 1;
        s_wvalid = 1;
        timeout = 0;
        while (!s_wready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_wready)
            $fatal(1, "W readiness timeout on stalled-output tag line");
        @(posedge clk); @(negedge clk); s_wvalid = 0;
    endtask

    task automatic send_first_line(input logic [1:0] expected_resp);
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[lane];
        send_cacheline(0, line, 64'hffff_ffff_ffff_ffff, expected_resp);
    endtask

    task automatic send_second_line_at(
        input int address_line,
        input logic [1:0] expected_resp
    );
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[8+lane];
        send_cacheline(address_line, line, 64'hffff_ffff_ffff_ffff,
                       expected_resp);
    endtask

    // The DDR-facing side also uses the R-Tile/mc_top single-beat contract.
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            downstream_address <= '0;
            downstream_aw_count <= 0;
            downstream_w_count <= 0;
            translator_feed_count <= 0;
            m_bvalid <= 0;
            m_bid <= 0;
            m_bresp <= 0;
            m_buser <= 0;
            for (int i = 0; i < 24; i++) captured_record[i] <= '0;
        end else begin
            if (dut.translator_in_valid && dut.translator_in_ready)
                translator_feed_count <= translator_feed_count + 1;
            if (m_awvalid && m_awready) begin
                check("downstream AW is one cache line",
                      m_awlen == 0 && m_awsize == 6 && m_awburst == 0);
                downstream_address <= m_awaddr;
                downstream_aw_count <= downstream_aw_count + 1;
                m_bid <= m_awid;
            end
            if (m_wvalid && m_wready) begin
                int base_word;
                base_word = ((downstream_address - RECORD_BASE) >> 3);
                check("downstream WLAST marks one cache line", m_wlast);
                for (int lane = 0; lane < 8; lane++) begin
                    if (m_wstrb[lane*8 +: 8] == 8'hff)
                        captured_record[base_word + lane] <=
                            m_wdata[lane*64 +: 64];
                end
                downstream_w_count <= downstream_w_count + 1;
                m_bvalid <= 1;
            end
            if (m_bvalid && m_bready) m_bvalid <= 0;
        end
    end

    initial begin
        input_record[0]=64'h0000080143584c54; input_record[1]=64'h1122334455667788;
        input_record[2]=64'h0000246801020304; input_record[3]=64'h0000000000000005;
        input_record[4]=64'h0000000000000040; input_record[5]=64'h0000000000000005;
        input_record[6]=64'h0000000001020304; input_record[7]=64'h0;
        input_record[8]=64'hfde7ec841fab6ca5; input_record[9]=64'hc97d54707cd3614a;
        input_record[10]=64'h563cdfe278defe2b; input_record[11]=64'h92b7f0fb006ef254;
        input_record[12]=64'hdda69515c9fd568a; input_record[13]=64'h2cb511f593d68247;
        input_record[14]=64'h6c0b14b01049605f; input_record[15]=64'h22504bf4ed4626c7;
        input_record[16]=64'h18a6fd6f47530a68; input_record[17]=64'hf0ee51f83b7bd1c1;

        for (int i = 0; i < 8; i++) expected_record[i] = input_record[i];
        expected_record[8]=64'hd36b1cc007f0e23c; expected_record[9]=64'hfd7c9a662ff71fd6;
        expected_record[10]=64'h6ec790ac0785f797; expected_record[11]=64'h09afce7db1dbe30b;
        expected_record[12]=64'h2a4d7199e2307892; expected_record[13]=64'h9c2737a3099e3858;
        expected_record[14]=64'h5693855134422ab9; expected_record[15]=64'h19fdd7908cf726f2;
        expected_record[16]=64'h4635955209a5d9d4; expected_record[17]=64'h6da86213b85256b4;

        rst_n=0; keys_valid=1; k1_key=K1; k2_key=K2;
        session_valid=0; session_update=0; session_revoke=0;
        session_id=64'h1122334455667788; epoch=32'h01020304;
        direction=0; stream_id=16'h1234; initial_sequence=5;
        s_awvalid=0; s_awid=8'h5a; s_awaddr=RECORD_BASE; s_awlen=0;
        s_awsize=6; s_awburst=0; s_awprot=0; s_awqos=0; s_awcache=0;
        s_awlock=0; s_awregion=0; s_awuser=0;
        s_wvalid=0; s_wdata=0; s_wstrb=0; s_wlast=1; s_wuser=0;
        s_bready=1; m_awready=1; m_wready=1; errors=0;
        repeat (5) @(posedge clk); rst_n=1;
        pulse_session_update();

        send_record(0);
        repeat (5) @(posedge clk);
        check("valid record commits three single-beat writes",
              downstream_aw_count == 3 && downstream_w_count == 3);
        for (int i = 0; i < 18; i++)
            check($sformatf("stored K2 word %0d matches vector", i),
                  captured_record[i] == expected_record[i]);

        pulse_session_update();
        send_record(1);
        repeat (5) @(posedge clk);
        check("bad K1 tag adds no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);

        // A line at any address other than base + line_index*64 must abort
        // the protected assembly instead of being spliced into the record.
        pulse_session_update();
        send_first_line(2'b00);
        send_second_line_at(2, 2'b10);
        repeat (5) @(posedge clk);
        check("discontinuous address adds no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);

        // Revocation between independently acknowledged cache lines must
        // discard the partial record.  Fill the complete maximum ciphertext
        // extent but omit the tag so authentication never starts. The new
        // session must remain closed while all 64 occupied ciphertext chunks
        // are scrubbed.
        pulse_session_update();
        send_max_partial_record();
        @(negedge clk); session_revoke = 1;
        #1;
        check("revoke immediately withdraws AW readiness", !s_awready);
        check("revoke immediately withdraws crypto readiness",
              !crypto_session_ready);
        check("revoke presents no stale host response", !s_bvalid);
        check("revoke presents no stale downstream write",
              !m_awvalid && !m_wvalid);
        @(posedge clk); @(negedge clk); session_revoke = 0;
        check("maximum partial revoke adds no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);

        begin
            int scrub_wait_cycles;
            @(negedge clk); session_update = 1;
            @(posedge clk); @(negedge clk); session_update = 0;
            scrub_wait_cycles = 0;
            while (!crypto_session_ready && scrub_wait_cycles < 2000) begin
                @(negedge clk);
                scrub_wait_cycles++;
            end
            if (!crypto_session_ready)
                $fatal(1, "maximum-record scrub readiness timeout");
            check("maximum-record readiness waits for sequential scrub",
                  scrub_wait_cycles >= MAX_RECORD_BYTES / 64);
            check("maximum-record scrub finishes within bounded overhead",
                  scrub_wait_cycles < 1200);
        end
        check("session revoke discards partial record", !busy);
        check("session revoke leaves no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);

        send_record(0);
        repeat (5) @(posedge clk);
        check("fresh session commits after partial-record revoke",
              downstream_aw_count == 6 && downstream_w_count == 6);

        // Accumulate a complete translated record in writer-owned storage and
        // expose its first downstream AW while AWREADY is stalled. Once VALID
        // is visible, a lifecycle update must preserve the AW and its payload,
        // finish that line's AW/W/B obligation, suppress later lines, then
        // scrub all occupied words before the replacement session is ready.
        pulse_session_update();
        send_first_line(2'b00);
        send_second_line_at(1, 2'b00);
        m_awready = 0;
        send_final_tag_without_waiting_for_b();
        begin
            int timeout;
            timeout = 0;
            while (!(m_awvalid && dut.output_word_count == 18) &&
                   timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!(m_awvalid && dut.output_word_count == 18))
                $fatal(1, "writer output-fill timeout");
        end
        check("stalled translated output has not committed",
              downstream_aw_count == 6 && downstream_w_count == 6);

        begin
            logic [92:0] stalled_aw_payload;
            int timeout;

            stalled_aw_payload = {
                m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                m_awuser
            };
            s_bready = 0;
            @(negedge clk); session_update = 1;
            #1;
            check("output-buffer update immediately withdraws readiness",
                  !crypto_session_ready && !s_awready);
            check("stalled downstream AW remains valid across lifecycle",
                  m_awvalid);
            check("stalled downstream AW payload is stable across lifecycle",
                  {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                   m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                   m_awuser} == stalled_aw_payload);
            @(posedge clk); @(negedge clk); session_update = 0;
            repeat (3) begin
                check("stalled downstream AW remains valid until accepted",
                      m_awvalid);
                check("stalled downstream AW payload remains stable",
                      {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                       m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                       m_awuser} == stalled_aw_payload);
                @(negedge clk);
            end

            m_awready = 1;
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "stalled-AW lifecycle host response timeout");
            check("stalled-AW lifecycle returns host SLVERR",
                  s_bresp == 2'b10);
            check("stalled-AW lifecycle completes exactly one output line",
                  downstream_aw_count == 7 && downstream_w_count == 7);
            s_bready = 1;
            @(posedge clk);
            @(negedge clk);
        end
        begin
            int scrub_cycles;
            int timeout;
            scrub_cycles = 0;
            timeout = 0;
            while (!dut.writer_scrub_done && timeout < 2000) begin
                check("public readiness stays closed during writer scrub",
                      !crypto_session_ready);
                @(negedge clk);
                scrub_cycles++;
                timeout++;
            end
            if (!dut.writer_scrub_done)
                $fatal(1, "writer-owned output scrub timeout");
            check("writer scrubbed each occupied output word",
                  scrub_cycles >= 17);
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "post-output-scrub session readiness timeout");
        end
        check("stalled-AW lifecycle emits no later output lines",
              downstream_aw_count == 7 && downstream_w_count == 7);

        send_record(0);
        repeat (5) @(posedge clk);
        check("fresh session commits after writer-owned scrub",
              downstream_aw_count == 10 && downstream_w_count == 10);
        for (int i = 0; i < 18; i++)
            check($sformatf("post-writer-scrub K2 word %0d matches", i),
                  captured_record[i] == expected_record[i]);

        // Once downstream AW has committed, lifecycle cancellation must keep
        // the matching W/B obligation alive, abort later lines, return host
        // SLVERR, and only then scrub/reopen the replacement session.
        pulse_session_update();
        send_first_line(2'b00);
        send_second_line_at(1, 2'b00);
        m_wready = 0;
        send_final_tag_without_waiting_for_b();
        begin
            int timeout;
            timeout = 0;
            while (!m_wvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!m_wvalid)
                $fatal(1, "committed downstream W stall timeout");
        end
        check("committed cancel has exactly one downstream AW",
              downstream_aw_count == 11 && downstream_w_count == 10);
        @(negedge clk); session_update = 1;
        #1;
        check("committed lifecycle keeps required W valid", m_wvalid);
        check("committed lifecycle remains fail closed",
              !crypto_session_ready && !s_awready);
        @(posedge clk); @(negedge clk); session_update = 0;
        m_wready = 1;
        begin
            int timeout;
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "committed lifecycle host response timeout");
        end
        check("committed lifecycle returns host SLVERR", s_bresp == 2'b10);
        begin
            int timeout;
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "committed lifecycle scrub readiness timeout");
        end
        check("committed lifecycle finishes only one downstream line",
              downstream_aw_count == 11 && downstream_w_count == 11);

        send_record(0);
        repeat (5) @(posedge clk);
        check("fresh session commits after committed-write scrub",
              downstream_aw_count == 14 && downstream_w_count == 14);
        for (int i = 0; i < 18; i++)
            check($sformatf("post-commit-scrub K2 word %0d matches", i),
                  captured_record[i] == expected_record[i]);

        // An accepted AW creates an upstream W/B obligation even if a
        // lifecycle update arrives before W. Drain the owed W, but never feed
        // it into the replacement translator session; return SLVERR and reopen
        // only after the old protocol/context obligation has retired.
        begin
            logic [511:0] first_line;
            int feed_before;
            int aw_before;
            int w_before;
            int timeout;

            first_line = '0;
            for (int lane = 0; lane < 8; lane++)
                first_line[lane*64 +: 64] = input_record[lane];

            pulse_session_update();
            feed_before = translator_feed_count;
            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            accept_aw_only(0);

            @(negedge clk);
            session_update = 1;
            #1;
            check("delayed-W update closes public session readiness",
                  !crypto_session_ready && !s_awready);
            check("delayed-W update retains owed W drain readiness", s_wready);
            @(posedge clk);
            @(negedge clk);
            session_update = 0;

            s_bready = 0;
            send_w_only(first_line, 64'hffff_ffff_ffff_ffff);
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "delayed-W lifecycle response timeout");
            check("delayed-W lifecycle returns SLVERR", s_bresp == 2'b10);
            check("delayed-W lifecycle never feeds replacement translator",
                  translator_feed_count == feed_before);
            check("delayed-W lifecycle produces no downstream DDR traffic",
                  downstream_aw_count == aw_before &&
                  downstream_w_count == w_before);
            s_bready = 1;
            @(posedge clk);
            @(negedge clk);

            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "delayed-W lifecycle recovery timeout");
            check("delayed-W lifecycle discards old writer context",
                  !dut.record_active);

            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            send_record(0);
            repeat (5) @(posedge clk);
            check("fresh record commits after delayed-W lifecycle abort",
                  downstream_aw_count == aw_before + 3 &&
                  downstream_w_count == w_before + 3);
            for (int i = 0; i < 18; i++)
                check($sformatf("post-delayed-W K2 word %0d matches", i),
                      captured_record[i] == expected_record[i]);
        end

        // The intermediate B may be backpressured after its line has entered
        // the translator. Once BVALID is visible, a lifecycle update must keep
        // BID/BRESP/BUSER stable while aborting the partial record and prevent
        // its continuation under the replacement session.
        begin
            logic [10:0] stalled_b_payload;
            int feed_after_line;
            int aw_before;
            int w_before;
            int timeout;

            pulse_session_update();
            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            s_bready = 0;
            send_first_line(2'b00);
            feed_after_line = translator_feed_count;
            check("intermediate B is held before lifecycle update", s_bvalid);
            stalled_b_payload = {s_bid, s_bresp, s_buser};

            @(negedge clk);
            session_update = 1;
            #1;
            check("stalled-B update closes public session readiness",
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            session_update = 0;
            check("stalled intermediate B remains present", s_bvalid);
            check("stalled intermediate B payload remains stable",
                  {s_bid, s_bresp, s_buser} == stalled_b_payload);
            check("already-present intermediate B remains OKAY",
                  s_bresp == 2'b00);
            repeat (3) begin
                check("stalled intermediate B remains valid until accepted",
                      s_bvalid);
                check("stalled intermediate B payload stays stable",
                      {s_bid, s_bresp, s_buser} == stalled_b_payload);
                @(negedge clk);
            end
            check("stalled-B lifecycle adds no translator feed",
                  translator_feed_count == feed_after_line);
            check("stalled-B lifecycle produces no downstream DDR traffic",
                  downstream_aw_count == aw_before &&
                  downstream_w_count == w_before);

            s_bready = 1;
            @(posedge clk);
            @(negedge clk);
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "stalled-B lifecycle recovery timeout");
            check("stalled-B lifecycle discards old writer context",
                  !dut.record_active);

            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            send_record(0);
            repeat (5) @(posedge clk);
            check("fresh record commits after stalled-B lifecycle abort",
                  downstream_aw_count == aw_before + 3 &&
                  downstream_w_count == w_before + 3);
            for (int i = 0; i < 18; i++)
                check($sformatf("post-stalled-B K2 word %0d matches", i),
                      captured_record[i] == expected_record[i]);
        end

        if (errors == 0) begin
            $display("ALL cache-line secure writer TESTS PASSED");
        end else begin
            $display("%0d cache-line secure writer TESTS FAILED", errors);
            $fatal(1, "cache-line secure writer regression failed");
        end
        $finish;
    end

    initial begin #1000000; $fatal(1, "TIMEOUT"); end
endmodule
