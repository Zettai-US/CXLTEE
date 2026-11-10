// Candidate hardware handoff block. Existing board tops retain legacy framing.
// The input is the RTL v1 64-byte authenticated K1 storage record format; it is
// not the separate CXLTC001 software storage format. The trusted owner supplies
// a unique GPU nonce and reservation bound atomically to two output pages.
// Hard reset requires external AXI/DMA quiescence; it cannot cancel writes
// already accepted outside this module or erase previously published memory.
`timescale 1ns/1ps
module cxltee_gpu_native_pipeline #(
  parameter int ADDR_WIDTH=64,
  parameter int ID_WIDTH=4
)(
  input logic clk,rst_n,clear_error,keys_valid,
  input logic [255:0] k1_key,k2_key,
  input logic session_valid,session_update,session_revoke,
  output logic session_ready,lifecycle_cleanup_done,
  input logic [63:0] session_id,initial_sequence,
  input logic [31:0] epoch,
  input logic direction,
  input logic [15:0] stream_id,
  input logic [31:0] native_key_generation,
  input logic context_valid,
  output logic context_ready,
  input logic [95:0] native_nonce,
  input logic [31:0] context_generation,
  input logic [63:0] reservation_id,
  input logic [15:0] context_length,
  input logic [ADDR_WIDTH-1:0] cipher_addr,tag_addr,
  input logic in_valid,
  output logic in_ready,
  input logic [63:0] in_data,
  output logic record_done,record_rejected,fatal_error,
  output logic [23:0] error_status,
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
  output logic slot_rejected,quarantined
);
  logic [31:0] active_generation;
  logic reservation_seen;
  logic [63:0] last_reservation;
  logic translator_context_ready,slot_context_ready;
  logic translator_cleanup_done,slot_cleanup_done;
  logic translator_context_valid,slot_context_valid;
  logic context_invalid_pulse,translator_rejected;
  logic native_out_valid,native_out_ready;
  logic [63:0] native_out_data;
  logic [9:0] native_word_count;
  logic [ADDR_WIDTH:0] cipher_end,tag_end;
  wire lifecycle_event=session_update||session_revoke||!session_valid||!keys_valid;
  wire reservation_fresh=!reservation_seen||(reservation_id>last_reservation);
  wire context_ok=reservation_fresh&&(context_length==4096)&&(context_generation==active_generation)&&
    cipher_addr[11:0]==0&&tag_addr[11:0]==0&&
    !cipher_end[ADDR_WIDTH]&&!tag_end[ADDR_WIDTH]&&
    ((cipher_end<={1'b0,tag_addr})||(tag_end<={1'b0,cipher_addr}));
  assign cipher_end={1'b0,cipher_addr}+(ADDR_WIDTH+1)'(4096);
  assign tag_end={1'b0,tag_addr}+(ADDR_WIDTH+1)'(4096);
  // One public handshake admits both halves of the same trusted context.
  // Bad descriptors are consumed/rejected before either child acquires it.
  // Every public handshake burns its ID. The monotonically increasing floor
  // resets only on hard reset/session_update. The trusted owner must preserve
  // global GPU nonce uniqueness across these boundaries and configured sessions.
  assign context_ready=translator_context_ready&&slot_context_ready&&!lifecycle_event;
  assign translator_context_valid=context_valid&&slot_context_ready&&context_ok&&!lifecycle_event;
  assign slot_context_valid=context_valid&&translator_context_ready&&context_ok&&!lifecycle_event;
  assign lifecycle_cleanup_done=translator_cleanup_done&&slot_cleanup_done;
  assign record_rejected=translator_rejected||context_invalid_pulse;
  always_ff @(posedge clk)begin
    if(!rst_n)begin
      active_generation<=0;native_word_count<=0;context_invalid_pulse<=0;
      reservation_seen<=0;last_reservation<=0;
    end
    else begin
      context_invalid_pulse<=context_valid&&context_ready&&!context_ok;
      if(session_update)begin
        active_generation<=native_key_generation;
        reservation_seen<=0;last_reservation<=0;
      end else if(context_valid&&context_ready)begin
        reservation_seen<=1;
        if(reservation_fresh)last_reservation<=reservation_id;
      end
      if(lifecycle_event||translator_rejected||fatal_error||record_done||
         (context_valid&&context_ready))native_word_count<=0;
      else if(native_out_valid&&native_out_ready)native_word_count<=native_word_count+1'b1;
    end
  end
  hdm_secure_record_translator #(.GPU_NATIVE_OUTPUT(1)) translator(
    .clk(clk),.rst_n(rst_n),.clear_error(clear_error),.keys_valid(keys_valid),.k1_key(k1_key),.k2_key(k2_key),
    .session_valid(session_valid),.session_update(session_update),.session_revoke(session_revoke),
    .session_ready(session_ready),.lifecycle_cleanup_done(translator_cleanup_done),
    .session_id(session_id),.initial_sequence(initial_sequence),.epoch(epoch),.direction(direction),.stream_id(stream_id),
    .native_key_generation(native_key_generation),.native_context_valid(translator_context_valid),
    .native_context_ready(translator_context_ready),.native_nonce(native_nonce),.native_context_generation(context_generation),
    .native_reservation_id(reservation_id),.native_context_length(context_length),
    .in_valid(in_valid),.in_ready(in_ready),.in_data(in_data),
    .out_valid(native_out_valid),.out_ready(native_out_ready),.out_data(native_out_data),
    .record_done(record_done),.record_rejected(translator_rejected),.fatal_error(fatal_error),.error_status(error_status));
  cxltee_gpu_native_slot_writer #(.ADDR_WIDTH(ADDR_WIDTH),.ID_WIDTH(ID_WIDTH)) writer(
    .clk(clk),.rst_n(rst_n),.session_valid(session_valid&&keys_valid),.revoke(session_revoke||session_update),
    .active_generation(active_generation),.desc_valid(slot_context_valid),.desc_ready(slot_context_ready),
    .desc_cipher_addr(cipher_addr),.desc_tag_addr(tag_addr),.desc_generation(context_generation),
    .desc_reservation_id(reservation_id),.desc_length(context_length),
    .s_valid(native_out_valid),.s_ready(native_out_ready),.s_data(native_out_data),.s_last(native_word_count==513),
    .record_abort(translator_rejected||fatal_error),
    .m_awid(m_awid),.m_awaddr(m_awaddr),.m_awlen(m_awlen),.m_awsize(m_awsize),.m_awburst(m_awburst),.m_awvalid(m_awvalid),.m_awready(m_awready),
    .m_wdata(m_wdata),.m_wstrb(m_wstrb),.m_wlast(m_wlast),.m_wvalid(m_wvalid),.m_wready(m_wready),
    .m_bid(m_bid),.m_bresp(m_bresp),.m_bvalid(m_bvalid),.m_bready(m_bready),
    .completion(completion),.completion_reservation_id(completion_reservation_id),.rejected(slot_rejected),.quarantined(quarantined),.cleanup_done(slot_cleanup_done));
`ifndef SYNTHESIS
  assert property(@(posedge clk) disable iff(!rst_n)
    translator_context_valid&&translator_context_ready |-> slot_context_valid&&slot_context_ready);
  assert property(@(posedge clk) disable iff(!rst_n)
    slot_context_valid&&slot_context_ready |-> translator_context_valid&&translator_context_ready);
  assert property(@(posedge clk) disable iff(!rst_n)
    native_out_valid&&native_out_ready |-> native_word_count<514);
`endif
endmodule
