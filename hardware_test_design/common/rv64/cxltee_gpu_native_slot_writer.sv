// Native GPU output profile: 4096 ciphertext bytes and a separate 16-byte tag.
// Descriptor/control inputs are trusted. This adapter does not authenticate a
// producer: connect only to the authenticated native translator output.
// Hard reset requires the owner to quiesce external DMA first. Reset cannot
// retract writes already accepted by an AXI fabric or scrub external memory.
`timescale 1ns/1ps
module cxltee_gpu_native_slot_writer #(
  parameter int ADDR_WIDTH=64,
  parameter int ID_WIDTH=4
)(
  input logic clk,rst_n,session_valid,revoke,
  input logic [31:0] active_generation,
  input logic desc_valid,
  output logic desc_ready,
  input logic [ADDR_WIDTH-1:0] desc_cipher_addr,desc_tag_addr,
  input logic [31:0] desc_generation,
  input logic [63:0] desc_reservation_id,
  input logic [15:0] desc_length,
  input logic s_valid,
  output logic s_ready,
  input logic [63:0] s_data,
  input logic s_last,record_abort,
  output logic [ID_WIDTH-1:0] m_awid,
  output logic [ADDR_WIDTH-1:0] m_awaddr,
  output logic [7:0] m_awlen,
  output logic [2:0] m_awsize,
  output logic [1:0] m_awburst,
  output logic m_awvalid,
  input logic m_awready,
  output logic [511:0] m_wdata,
  output logic [63:0] m_wstrb,
  output logic m_wlast,m_wvalid,
  input logic m_wready,
  input logic [ID_WIDTH-1:0] m_bid,
  input logic [1:0] m_bresp,
  input logic m_bvalid,
  output logic m_bready,
  output logic completion,
  output logic [63:0] completion_reservation_id,
  output logic rejected,quarantined,cleanup_done
);
  typedef enum logic [3:0] {IDLE,RECEIVE,SEALED,AW,WDATA,BRESP,SCRUB,QUARANTINE} state_t;
  state_t state;
  wire [63:0] private_words[0:513];
  logic [9:0] word_count;
  logic [6:0] line_index;
  logic [ADDR_WIDTH-1:0] cipher_addr,tag_addr;
  logic [31:0] generation;
  logic [63:0] reservation;
  logic poisoned,scrub_to_quarantine,completion_pending;
  logic revoke_q;
  // Timing-critical datapath registers: the admission strobe cone and the
  // 8-word serialize span long physical routes at 400MHz, so both are cut by
  // one register stage inside this module (see the abort-latency proposal).
  logic [63:0] staged_data_local;
  logic staged_last_local,s_vld_q;
  logic [511:0] m_wdata_q;
  logic [ADDR_WIDTH:0] cipher_end,tag_end;
  // Generation capture handshake (single-domain structure, CDC-safe shape).
  // The reservation generation belongs to the protected control block, which
  // commits it from the cfg mailbox through that block's own dual-clock
  // request/acknowledge; this domain therefore receives a register value and
  // never a live cfg bus. A multi-bit bus must still not enter a compare cone
  // as a routed operand, so the value is re-captured into local registers:
  //   active_generation_q - a same-domain repeater, one cycle behind the
  //     source; the request/capture loop is register-to-register on both
  //     sides.
  //   generation_live_q - the qualified copy the record lifecycle compares
  //     against. The source raises a request while its stable value differs
  //     from this copy; the request is qualified through two register stages
  //     before the capture, and the request retires when the copies agree, so
  //     the source-held value is stable from request until acknowledge. No
  //     mixed-bit state can be sampled, and none can be held by a register.
  //   gen_pending - a capture in flight. It suppresses a registered
  //     publication so a completion can never be observed under a stale
  //     generation.
  // A mid-record generation change therefore still reaches lifecycle_bad —
  // repeater, request, two qualified stages, capture: a bounded lag of about
  // five cycles from the control register — and the request stays raised until
  // the copies agree, so the event cannot be lost. The compare itself is
  // register-to-register, and gen_pending suppresses the one registered
  // publication pulse for the whole window (that pulse is held, not dropped,
  // so the endpoint's FINAL_WAIT can never miss it).
  logic [31:0] active_generation_q;
  // Preserve this existing capture boundary only; no added logical latency.
  (* preserve *) logic [31:0] generation_live_q;
  logic gen_request_q,gen_request_sync_q,record_abort_q;
  wire gen_request=(generation_live_q!=active_generation_q);
  wire gen_pending=gen_request_q||gen_request_sync_q;
  // record_abort_q: the collector/scalar abort cone is registered once at this
  // boundary. Publication stays raw-suppressed (below), so the only effect of
  // the one-cycle lag is that already accepted words may still land in
  // private storage; SCRUB zeroes all 514 words before this slot can be
  // reused, so lagged content is never published or reused.
  // revoke_q: staging/completion gates may lag raw revoke by one cycle
  // because record starts (desc_ready) and publications (higher level) are
  // raw-suppressed; see the abort-latency timing-fix proposal.
  wire lifecycle_bad=revoke_q||!session_valid||(generation!=generation_live_q);
  // The accept-time descriptor check compares the values actually offered this
  // cycle (a single event per record, already gated by desc_valid) so a
  // descriptor can never be admitted against a repeater that is still one
  // cycle behind a just-changed generation. The steady-state lifecycle compare
  // above is the timing-critical one and uses the qualified copy.
  // Equal-sized aligned pages are disjoint iff their bases differ.
  // The highest page still fails: its widened exclusive end would overflow.
  localparam logic [ADDR_WIDTH-1:0] TOP_PAGE_BASE={{(ADDR_WIDTH-12){1'b1}},12'b0};
  wire descriptor_ok=(desc_length==16'd4096)&&
    (desc_generation==active_generation)&&
    (desc_cipher_addr[11:0]==0)&&(desc_tag_addr[11:0]==0)&&
    (desc_cipher_addr!=TOP_PAGE_BASE)&&
    (desc_tag_addr!=TOP_PAGE_BASE)&&
    (desc_cipher_addr!=desc_tag_addr);
  // Reserve entire pages. Checking a widened exclusive end also rejects a
  // page at the top of the address space, avoiding wrapped range arithmetic.
  assign cipher_end={1'b0,desc_cipher_addr}+(ADDR_WIDTH+1)'(4096);
  assign tag_end={1'b0,desc_tag_addr}+(ADDR_WIDTH+1)'(4096);
  // Lifecycle events also suppress a registered publication in the cycle
  // before a consumer can sample it. Already observed publication is owned
  // by the higher-level revocation protocol. An in-flight generation capture
  // suppresses it as well, so no completion is ever observed under a stale
  // generation; the endpoint holds in FINAL_WAIT until the pulse arrives.
  assign completion=completion_pending&&!revoke&&!lifecycle_bad&&!record_abort&&!gen_pending&&
                    (generation==active_generation);
  assign desc_ready=(state==IDLE)&&session_valid&&!revoke;
  // s_ready is register-only: neither the generation compare nor the abort
  // cone may sit in the upstream ready path (that path reaches the producer
  // output staging and the endpoint word counter at 400MHz). The upstream
  // already holds valid and data until accepted, and the abort/lifecycle
  // terms below still retire the record into SCRUB, so a word accepted in the
  // one lag cycle is scrubbed rather than published.
  assign s_ready=(state==RECEIVE);
  assign cleanup_done=(state==IDLE)||(state==QUARANTINE);
  assign quarantined=(state==QUARANTINE);
  assign m_awid='0;
  assign m_awaddr=(line_index==64)?tag_addr:(cipher_addr+ADDR_WIDTH'(line_index)*ADDR_WIDTH'(64));
  assign m_awlen=0;
  assign m_awsize=6;
  assign m_awburst=1;
  // Once AWVALID has been presented it remains an obligation even on revoke.
  assign m_awvalid=(state==AW);
  assign m_wvalid=(state==WDATA);
  assign m_wlast=1;
  assign m_wstrb=(line_index==64)?64'hffff:64'hffffffffffffffff;
  assign m_bready=(state==BRESP);
  // AES block stream presents low64 first; AXI byte lane zero must hold
  // the first conventional big-endian AES block byte. Swap word pairs and
  // reverse bytes within each word, for ciphertext and tag alike.
  function automatic logic [63:0] native_word(input logic [63:0] value);
    for(int b=0;b<8;b++)native_word[8*b+:8]=value[8*(7-b)+:8];
  endfunction
  // The 8-word serialize runs during SEALED into m_wdata_q; WDATA presents
  // the register only, so the private_words fanout never reaches the MC.
  always_ff @(posedge clk)begin
    if(!rst_n)m_wdata_q<=0;
    else if(state==SEALED)begin
      if(line_index==64)begin
        m_wdata_q[63:0]<=native_word(private_words[513]);
        m_wdata_q[127:64]<=native_word(private_words[512]);
        // The tag line drives only 64'hffff strobes, but the unmasked upper
        // words are still visible on the wire: present zero padding rather
        // than whatever the previous cipher line left in the serialize
        // register.
        m_wdata_q[511:128]<=0;
      end else for(int j=0;j<8;j++)m_wdata_q[64*j+:64]<=native_word(private_words[int'(line_index)*8+(j^1)]);
    end
  end
  assign m_wdata=(state==WDATA)?m_wdata_q:'0;
  // Capture private input data locally. Abort/state/write decisions are unchanged.
  // A discard may update this unobserved staging register on its closing edge;
  // no RAM write or publication consumes that value, and SCRUB clears it before reuse.
  always_ff @(posedge clk) begin
    if (!rst_n) begin
      staged_data_local <= '0;
      staged_last_local <= 1'b0;
    end else if (state == SCRUB) begin
      staged_data_local <= '0;
      staged_last_local <= 1'b0;
    end else if ((state == RECEIVE) && s_valid) begin
      staged_data_local <= s_data;
      staged_last_local <= s_last;
    end
  end
  // The separately proved IDLE invariant also establishes word_count == 0.
  // Preserve the existing staged-word, abort and last-word decisions exactly.
  always_ff @(posedge clk) begin
    if (!rst_n)
      word_count <= '0;
    else if ((state == IDLE) || (state == SCRUB))
      word_count <= '0;
    else if (state == RECEIVE) begin
      if (lifecycle_bad || record_abort_q) begin
        // Hold through the transition to SCRUB.
      end else if (s_vld_q) begin
        if (staged_last_local != (word_count == 513)) begin
          // Malformed last-word metadata: hold until SCRUB.
        end else if (word_count == 513) begin
          // Final accepted staged word transitions to SEALED without increment.
        end else begin
          word_count <= word_count + 1'b1;
        end
      end
    end
  end
  // IDLE is entered only by reset or SCRUB, both of which establish index 0.
  // Keep progress local: descriptor admission must not control this counter.
  // Presented AXI obligations retain the original BRESP/poison/abort priority.
  always_ff @(posedge clk) begin
    if (!rst_n)
      line_index <= '0;
    else if ((state == IDLE) || (state == SCRUB))
      line_index <= '0;
    else if ((state == BRESP) && m_bvalid) begin
      if (poisoned || lifecycle_bad || record_abort_q ||
          m_bid != '0 || m_bresp != 0) begin
        // Hold until SCRUB; do not cancel an already presented obligation.
      end else if (line_index == 64) begin
        // Final line holds through the transition to SCRUB.
      end else begin
        line_index <= line_index + 1'b1;
      end
    end
  end
  always_ff @(posedge clk)begin
    if(!rst_n)begin
      state<=IDLE;cipher_addr<=0;tag_addr<=0;
      generation<=0;reservation<=0;poisoned<=0;scrub_to_quarantine<=0;
      completion_pending<=0;completion_reservation_id<=0;rejected<=0;
      revoke_q<=0;record_abort_q<=0;
      active_generation_q<=0;generation_live_q<=0;
      gen_request_q<=0;gen_request_sync_q<=0;s_vld_q<=0;
      // Bank-local owners perform the same complete synchronous clear.
    end else begin
      // A publication pulse is held while a generation capture is in flight
      // instead of being dropped, so the one-cycle pulse can never be lost to
      // gen_pending (the control block cannot commit a new generation while
      // the endpoint is busy, so this is a hold-safe guard, not a wait).
      completion_pending<=completion_pending&&gen_pending;rejected<=0;
      revoke_q<=revoke;
      record_abort_q<=record_abort;
      // Generation capture: repeaters, then the two-stage qualified request,
      // then the acknowledged capture. The source holds the value stable until
      // the copies agree, so this is a register-to-register transfer.
      active_generation_q<=active_generation;
      gen_request_q<=gen_request;
      gen_request_sync_q<=gen_request_q;
      if(gen_request_sync_q)generation_live_q<=active_generation_q;
      case(state)
        IDLE:begin
          if(desc_valid&&desc_ready)begin
            if(descriptor_ok)begin
              cipher_addr<=desc_cipher_addr;tag_addr<=desc_tag_addr;
              // Both copies latch the live descriptor generation, never a
              // repeater: the record must be admitted under the value that is
              // actually being offered this cycle, and the qualified copy must
              // start equal to it or the first lifecycle compare would fire
              // spuriously on a copy that is still catching up.
              generation<=desc_generation;reservation<=desc_reservation_id;
              generation_live_q<=desc_generation;
              poisoned<=0;scrub_to_quarantine<=0;
              s_vld_q<=1'b0;
              state<=RECEIVE;
            end else rejected<=1;
          end
        end
        RECEIVE:begin
          if(lifecycle_bad||record_abort_q)begin
            rejected<=1;s_vld_q<=1'b0;state<=SCRUB;
          end
          else if(s_vld_q)begin
            if(staged_last_local!=(word_count==513))begin rejected<=1;state<=SCRUB;end
            else begin
              // Bank-local owner commits this exact staged word on this edge.
              if(word_count==513)begin state<=SEALED;s_vld_q<=1'b0;end
              else begin
                if(!s_valid)s_vld_q<=1'b0;
              end
            end
          end else if(s_valid&&s_ready)begin
            s_vld_q<=1'b1;
          end
        end
        SEALED:begin
          if(revoke||record_abort||lifecycle_bad||record_abort_q)begin
            rejected<=1;state<=SCRUB;
            // Previous lines may already be externally visible.
            scrub_to_quarantine<=(line_index!=0);
          end
          else state<=AW;
        end
        AW:begin
          if(lifecycle_bad||record_abort_q)poisoned<=1;
          if(m_awready)state<=WDATA;
        end
        WDATA:begin
          if(lifecycle_bad||record_abort_q)poisoned<=1;
          if(m_wready)state<=BRESP;
        end
        BRESP:begin
          if(lifecycle_bad||record_abort_q)poisoned<=1;
          if(m_bvalid)begin
            if(poisoned||lifecycle_bad||record_abort_q||m_bid!='0||m_bresp!=0)begin
              rejected<=1;scrub_to_quarantine<=1;state<=SCRUB;
            end else if(line_index==64)begin
              completion_pending<=1;completion_reservation_id<=reservation;state<=SCRUB;
            end else begin state<=SEALED;end
          end
        end
        SCRUB:begin
          // Bank-local owners perform the same complete synchronous clear.
          cipher_addr<=0;tag_addr<=0;generation<=0;reservation<=0;poisoned<=0;
          s_vld_q<=1'b0;
          // A lifecycle event before publication is sampled must also
          // quarantine a fully written but unpublished slot.
          state<=(scrub_to_quarantine||(completion_pending&&(revoke||record_abort||lifecycle_bad||record_abort_q||
                  (generation!=active_generation))))?QUARANTINE:IDLE;
        end
        QUARANTINE:begin end // Only a qualified hard reset retires this slot.
        default:state<=SCRUB;
      endcase
    end
  end

  // Exact-cycle local RECEIVE controls. After a sampled reset, every bit is
  // equal to (state==RECEIVE); its D function is the complete original state
  // transition predicate, including malformed-last and abort priorities.
  // These copies add no interface or storage-write cycle.
  (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
  logic [16:0] receive_bank_q;
  wire receive_bank_next=
    ((state==IDLE)&&desc_valid&&desc_ready&&descriptor_ok)||
    ((state==RECEIVE)&&!lifecycle_bad&&!record_abort_q&&
     !(s_vld_q&&((staged_last_local!=(word_count==513))||(word_count==513))));
  always_ff @(posedge clk) begin
    if(!rst_n) receive_bank_q<='0;
    // A newly entered RECEIVE cycle has no staged word yet. Capturing
    // the current state is sufficient before the first possible commit.
    // SCRUB has independent priority, including malformed-last exits.
    else receive_bank_q<={17{state==RECEIVE}};
  end
  // Bank-local SCRUB state replicas. Each D is the complete canonical
  // next-state predicate, including invalid encodings. No erase, publication,
  // AW offer, held AXI obligation, or cleanup indication gains a cycle.
  (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
  logic [16:0] scrub_bank_q;
  wire scrub_bank_next=
    ((state==RECEIVE)&&(lifecycle_bad||record_abort_q||
      (s_vld_q&&(staged_last_local!=(word_count==513)))))||
    ((state==SEALED)&&(revoke||record_abort||lifecycle_bad||record_abort_q))||
    ((state==BRESP)&&m_bvalid&&(poisoned||lifecycle_bad||record_abort_q||
      m_bid!='0||m_bresp!=0||line_index==64))||
    !(state==IDLE||state==RECEIVE||state==SEALED||state==AW||
      state==WDATA||state==BRESP||state==SCRUB||state==QUARANTINE);
  always_ff @(posedge clk) begin
    if(!rst_n) scrub_bank_q<='0;
    else scrub_bank_q<={17{scrub_bank_next}};
  end
  generate
    for(genvar bank=0;bank<17;bank=bank+1) begin: private_word_banks
      localparam integer DEPTH=(bank==16)?2:32;
      localparam integer ROW_WIDTH=(bank==16)?1:5;
      logic [63:0] words[0:DEPTH-1];
      wire [ROW_WIDTH-1:0] local_row=word_count[ROW_WIDTH-1:0];
      for(genvar row=0;row<DEPTH;row=row+1) begin: logical_alias
        assign private_words[bank*32+row]=words[row];
      end
      always_ff @(posedge clk) begin
        if(!rst_n) begin
          for(integer row=0;row<DEPTH;row=row+1) words[row]<='0;
        end else if(scrub_bank_q[bank]) begin
          for(integer row=0;row<DEPTH;row=row+1) words[row]<='0;
        end else if(receive_bank_q[bank]&&!lifecycle_bad&&!record_abort_q&&s_vld_q&&
                    (staged_last_local==(word_count==513))&&(word_count[9:5]==bank)&&
                    ((bank<16)||(word_count[4:1]==0))) begin
          words[local_row]<=staged_data_local;
        end
      end
    end
  endgenerate

`ifndef SYNTHESIS
  initial begin
    assert(ADDR_WIDTH>=13)else $fatal(1,"native slot needs page address width");
    assert(ID_WIDTH>0)else $fatal(1,"AXI ID width must be positive");
  end
  assert property(@(posedge clk) disable iff(!rst_n) m_awvalid&&!m_awready |=> m_awvalid&&$stable(m_awaddr));
  assert property(@(posedge clk) disable iff(!rst_n) m_wvalid&&!m_wready |=> m_wvalid&&$stable(m_wdata)&&$stable(m_wstrb));
  assert property(@(posedge clk) disable iff(!rst_n) completion |-> !quarantined);
`endif
endmodule
