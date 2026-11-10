// SIMULATION-QUALIFIED bounded CXLTC001 bridge. Trusted inputs are a canonical
// catalog header, derived per-object K1, K2 and an externally reserved nonce.
// No HKDF, SHA catalog digest, attestation, DMA or persistent replay state here.
module cxltee_cxltc001_native_producer #(
 // Only the actual scalar parent enables this: its active_generation is
 // exactly descriptor_generation sampled on the same clk/reset_n edge.
 // Default callers retain the original independent-input contract.
 parameter bit PARENT_GEN_CAPTURE_SAME_EDGE=1'b0
) (
 input logic clk, rst_n, revoke,
 input logic context_valid, output logic context_ready,
 input logic [63:0] active_generation, descriptor_generation, reservation_id,
 input logic [1023:0] expected_header,
 input logic [255:0] k1_key, k2_key,
 input logic [95:0] native_nonce,
 input logic in_valid, output logic in_ready, input logic [63:0] in_data,
 output logic out_valid, input logic out_ready, output logic [63:0] out_data,
 output logic done, output logic [7:0] error_status,
 output logic k1_authenticated
);
 typedef enum logic [3:0] {SCRUB,IDLE,COLLECT,KEY,KEYWAIT,START,AAD,DATA,WAITDATA,AUTH,ERECORD,EPLAIN,EOUT} state_t;
 state_t state;
 // Four physical reset-release banks. Assertion follows the parent reset
 // asynchronously; all branches must release before the full scrub begins.
 // Preserve only these reset-controller flops so synthesis cannot merge the
 // identical chains back into one high-fanout release register.
 (* preserve, dont_merge,
    altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS; -name PRESERVE_REGISTER ON; -name DONT_MERGE_REGISTER ON" *)
 logic [2:0] rst_release_main_chain,rst_release_skid_chain,
             rst_release_auth_chain,rst_release_enc_chain;
 wire rst_main_n=rst_release_main_chain[2];
 wire rst_skid_n=rst_release_skid_chain[2];
 wire rst_auth_n=rst_release_auth_chain[2];
 wire rst_enc_n=rst_release_enc_chain[2];
 wire reset_branches_ready=rst_main_n&&rst_skid_n&&rst_auth_n&&rst_enc_n;
 always_ff @(posedge clk or negedge rst_n) begin
  if(!rst_n) begin
   rst_release_main_chain<=0;rst_release_skid_chain<=0;
   rst_release_auth_chain<=0;rst_release_enc_chain<=0;
  end else begin
   rst_release_main_chain<={rst_release_main_chain[1:0],1'b1};
   rst_release_skid_chain<={rst_release_skid_chain[1:0],1'b1};
   rst_release_auth_chain<={rst_release_auth_chain[1:0],1'b1};
   rst_release_enc_chain<={rst_release_enc_chain[1:0],1'b1};
  end
 end
 logic revoke_q;
 logic gen_mismatch_q;
 wire [63:0] raw [0:543];
 logic [63:0] raw_head[0:15],raw_tail[0:15];
 // Logical aliases retain the original private memory layout for inspection.
 wire [511:0] plain [0:63];
 wire [511:0] plain_read_lanes;
 logic [1023:0] hdr;
 logic [255:0] key1,key2;
 logic [95:0] nonce2;
 logic [63:0] highwater;
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic [63:0] generation;
 logic seen;
 logic [9:0] idx,scrub_idx;
 logic [5:0] chunk;
 logic [2:0] aadi;
 logic [8:0] pwi;
 wire [8:0] next_pwi=pwi+9'd1;
 // Cached next address: read_pointer_q == (pwi + 1) mod 512 after reset.
 // This removes the increment from the plaintext read-address cone while
 // retaining the existing data_q register and every external cycle.
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic [8:0] read_pointer_q;
 logic bad;
 logic ar,adr,aadr,dov,av,af;
 logic [511:0] din,dout;
 logic [127:0] tag,aadin;
 logic er,edr,ev,edone,ezdone;
 logic [63:0] eo;
 logic [7:0] ee;
 logic [63:0] gen_xor_q;
 // Compile O: registered EPLAIN read feed. plain[] is static during EPLAIN
 // (WAITDATA completed before AUTH), so a pwi-advance prefetch pipeline
 // presents the exact current word from a register — the pwi -> read-decode
 // -> tag_latched path (−1.527, 9 paths in compile M) becomes reg-to-reg.
 logic [63:0] data_q;
 // Input skid (one entry, capture-while-consume). The collector endpoint's
 // staged word and its valid arrive over long physical routes; they terminate
 // on these registers with no downstream cone, and COLLECT consumes a local
 // register-to-register operand at one word per cycle. in_ready stays a short
 // registered cone (live and state are both registers), and the upstream word
 // staging holds valid and data until accepted, so the skid costs one bubble
 // at the start of a stream and never drops or reorders a word. Suppression is
 // the registered one (live/abort_now): a word captured in the lag cycle only
 // lands in raw[] and is cleared by the abort scrub, so it cannot reach a
 // publication or a K1 comparison that outlives the record.
 logic in_vld_q;
 logic [63:0] in_data_q;
 wire collect_consume=(state==COLLECT)&&in_vld_q;
 // Internal processing suppression is registered to bound the control cone.
 // Public record/input/output handshakes use boundary_live below and retain
 // immediate raw revoke/generation closure.
 wire live = rst_n && !revoke_q && (state==IDLE || !gen_mismatch_q);
 // Public handshakes close on the current lifecycle inputs. The registered
 // live/abort terms remain internal processing cuts, never publication policy.
 wire boundary_live = rst_n && reset_branches_ready && !revoke &&
                      (state==IDLE || active_generation==generation);
 // An internally accepted lag-cycle word is private and is erased by SCRUB.
 wire abort_now = revoke_q || (gen_mismatch_q && state!=IDLE && state!=SCRUB);
 function automatic [63:0] swap64(input [63:0] x);
  for(integer b=0;b<8;b=b+1) swap64[63-b*8 -:8]=x[b*8 +:8];
 endfunction
 function automatic logic canonical(input [1023:0] h);
  return h[1023 -:64]==64'h43584c5443303031 && h[703 -:64]!=0 &&
         h[639 -:64]==0 && h[575 -:32]==32'd4096 &&
         h[543 -:96]==96'h43584c530000000000000000 && h[447:0]==0;
 endfunction
 // Exact lookahead for the actual parent capture, not a delayed permission.
 // active_generation after this edge equals the current descriptor_generation;
 // the next retained generation is either zero, the accepted old capture, or
 // its held value. The reset-closed relation must be proved on the actual RTL
 // and actual scalar binding before this specialization can be compiled.
 wire enc_boundary_live;
 generate if(PARENT_GEN_CAPTURE_SAME_EDGE) begin: enc_ready_local
  wire generation_load=!abort_now && state==IDLE && context_valid && context_ready &&
      !(descriptor_generation!=active_generation ||
        (seen && reservation_id<=highwater) || !canonical(expected_header));
  (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
  logic [63:0] retained_generation_q;
  (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
  logic generation_mismatch_q;
  always_ff @(posedge clk or negedge rst_main_n) begin
   if(!rst_main_n) retained_generation_q<=0;
   else if(generation_load) retained_generation_q<=active_generation;
  end
  always_ff @(posedge clk or negedge rst_n) begin
   if(!rst_n) generation_mismatch_q<=0;
   else if(!rst_main_n) generation_mismatch_q<=(descriptor_generation!=64'd0);
   else if(generation_load) generation_mismatch_q<=(descriptor_generation!=active_generation);
   else generation_mismatch_q<=(descriptor_generation!=retained_generation_q);
  end
  assign enc_boundary_live=rst_n && reset_branches_ready && !revoke &&
      (state==IDLE || !generation_mismatch_q);
 end else begin: enc_ready_original
  assign enc_boundary_live=boundary_live;
 end endgenerate
 always_comb begin
  tag={swap64(raw[528]),swap64(raw[529])};
  aadin=hdr[1023-aadi*128 -:128];
 end
 assign context_ready=boundary_live && state==IDLE;
 assign in_ready=boundary_live && state==COLLECT;
 assign out_valid=boundary_live && state==EOUT && ev;
 // Input skid capture. in_valid only qualifies this register write, so the
 // upstream valid route ends here; the abort flush (abort_now) plus the
 // state-leave condition keep a dead record's word out of the crypto stages.
 always_ff @(posedge clk or negedge rst_skid_n) begin
  if(!rst_skid_n) begin in_vld_q<=0;in_data_q<=0; end
  else if(state!=COLLECT||abort_now) begin in_vld_q<=0;in_data_q<=0; end
  else begin
   in_vld_q<=in_valid;
   if(in_valid)in_data_q<=in_data;
  end
 end
 assign out_data=out_valid ? eo : 64'b0;
 aes_gcm_256 dec(.clk(clk),.rst_n(rst_auth_n),.zeroize(state==SCRUB || abort_now),
  .start(state==START),.encrypt(1'b0),.ready(ar),.done(),.auth_fail(af),.auth_valid(av),
  .key(key1),.key_valid(state==KEY),.iv(96'h43584c530000000000000000),
  .data_in(din),.data_valid(live && state==DATA),.data_ready(adr),.data_last(chunk==63),
  .data_blocks(3'd4),.data_out(dout),.data_out_valid(dov),
  .aad(aadin),.aad_valid(live && state==AAD),.aad_ready(aadr),.aad_last(aadi==7),
  .tag_out(),.tag_in(tag),.tag_valid());
 hdm_record_encrypt #(.GPU_NATIVE_OUTPUT(1'b1)) enc(
  .clk(clk),.rst_n(rst_enc_n),.zeroize(state==SCRUB || state==IDLE || abort_now),
  .zeroize_done(ezdone),.clear_error(1'b0),.keys_valid(state!=SCRUB && state!=IDLE && !abort_now),
  .k2_key(key2),.record_valid(live && state==ERECORD),.record_ready(er),
  .record_aad(512'b0),.record_nonce(nonce2),.record_length(16'd4096),
  .data_valid(live && state==EPLAIN),.data_ready(edr),
  .data(data_q),.data_last(pwi==511),
  .out_valid(ev),.out_ready(out_ready && enc_boundary_live && state==EOUT),.out_data(eo),
  .record_done(edone),.error_status(ee));
 always_ff @(posedge clk or negedge rst_main_n) begin
  if(!rst_main_n) begin
   state<=SCRUB; scrub_idx<=0; idx<=0; chunk<=0; aadi<=0; pwi<=0;
   hdr<=0;key1<=0;key2<=0;nonce2<=0;generation<=0;highwater<=0;seen<=0;
   done<=0;error_status<=0;k1_authenticated<=0;bad<=0;gen_xor_q<=0;data_q<=0;
   revoke_q<=0;gen_mismatch_q<=0;
  end else begin
   done<=0;
   revoke_q<=revoke;
   gen_xor_q<=(state!=IDLE)?(active_generation^generation):'0;
   gen_mismatch_q<=(state!=IDLE)&&(|gen_xor_q);
   if(abort_now && state!=SCRUB) begin
    state<=SCRUB;scrub_idx<=0;error_status<=8'h08;k1_authenticated<=0;
    hdr<=0;key1<=0;key2<=0;nonce2<=0;data_q<=0;
   end else case(state)
    SCRUB: begin
     hdr<=0;key1<=0;key2<=0;nonce2<=0;k1_authenticated<=0;data_q<=0;
     if(!reset_branches_ready) scrub_idx<=0;
     else begin
      
      
      if(scrub_idx==543) begin state<=IDLE;scrub_idx<=0;end
      else scrub_idx<=scrub_idx+10'd1;
     end
    end
    IDLE: if(context_valid && context_ready) begin
     // Every publicly acknowledged reservation attempt burns its high water.
     if(!seen || reservation_id>highwater) highwater<=reservation_id;
     seen<=1;
     if(descriptor_generation!=active_generation || (seen && reservation_id<=highwater) || !canonical(expected_header)) begin
      error_status<=8'h01;done<=1;
     end else begin
      hdr<=expected_header;key1<=k1_key;key2<=k2_key;nonce2<=native_nonce;
      generation<=active_generation;
      idx<=0;bad<=0;error_status<=0;state<=COLLECT;
     end
    end
    COLLECT: if(collect_consume) begin
     
     if(idx<16 && swap64(in_data_q)!=hdr[1023-idx*64 -:64]) bad<=1;
     if(idx>=530 && in_data_q!=0) bad<=1;
     if(idx==543) begin
      if(bad || in_data_q!=0) begin error_status<=8'h02;done<=1;state<=SCRUB;scrub_idx<=0;end
      else state<=KEY;
     end else idx<=idx+10'd1;
    end
    KEY: state<=KEYWAIT;
    KEYWAIT: if(ar) state<=START;
    START: if(ar) begin state<=AAD;aadi<=0;end
    AAD: if(aadr) begin if(aadi==7) begin state<=DATA;chunk<=0;end else aadi<=aadi+3'd1;end
    DATA: if(adr) state<=WAITDATA;
    WAITDATA: if(dov) begin
     
     if(chunk==63) state<=AUTH;else begin chunk<=chunk+6'd1;state<=DATA;end
    end
    AUTH: if(av) begin
     if(af) begin error_status<=8'h04;done<=1;state<=SCRUB;scrub_idx<=0;end
     else begin k1_authenticated<=1;state<=ERECORD;end
    end
    ERECORD: if(er) begin pwi<=0;data_q<=plain_read_lanes[63:0];state<=EPLAIN;end
    EPLAIN: if(edr) begin
     if(pwi==511) begin state<=EOUT;data_q<=0;end
     else begin
      pwi<=next_pwi;data_q<=plain_read_lanes[read_pointer_q[2:0]*64 +:64];
     end
    end
    EOUT: if(edone) begin done<=1;state<=SCRUB;scrub_idx<=0;end
    default: state<=SCRUB;
   endcase
  end
 end
 // Independent private-memory owners. Every effective write is identical to
 // the original FSM. SCRUB already implies the all-branch reset predicate;
 // collection/auth writes retain main reset and abort suppression. No new
 // pipeline cycle or public/cleanup control is introduced.
 // Static payload lanes: each cycle still writes/scrubs the same one word.
 // The eight AES input lanes read independent clocked 64-row memories.
 // Flat aliases preserve the logical private-memory layout for inspection.
 wire [5:0] raw_write_row=idx[8:3]-6'd2;
 wire [5:0] raw_scrub_row=scrub_idx[8:3]-6'd2;
 // Predict the address needed after this edge; no public state or cycle added.
 // Every transition into DATA occurs from AAD, WAITDATA, or stalled DATA,
 // where none of the payload banks is being written.
 wire [5:0] raw_prefetch_row=(state==WAITDATA && dov && chunk!=6'd63) ?
      chunk+6'd1 : ((state==DATA) ? chunk : 6'd0);
 wire [8:0] plain_prefetch_next_pointer=read_pointer_q+9'd1;
 wire [5:0] plain_prefetch_row=(state==EPLAIN) ?
      ((edr && pwi!=9'd511) ? plain_prefetch_next_pointer[8:3] : read_pointer_q[8:3]) : 6'd0;
 wire plain_write_enable=(state==SCRUB && reset_branches_ready && scrub_idx<64) ||
      (rst_main_n && !abort_now && state==WAITDATA && dov);
 generate
  for(genvar h=0;h<16;h=h+1) begin: raw_edge_alias
   assign raw[h]=raw_head[h];
   assign raw[528+h]=raw_tail[h];
  end
  for(genvar bank=0;bank<8;bank=bank+1) begin: raw_payload_banks
   (* ramstyle = "M20K" *) logic [63:0] words[0:63];
   logic [63:0] read_q;
   wire write_enable=(state==SCRUB && reset_branches_ready && scrub_idx>=16 &&
        scrub_idx<528 && scrub_idx[2:0]==bank) ||
        (rst_main_n && !abort_now && state==COLLECT && collect_consume &&
         idx>=16 && idx<528 && idx[2:0]==bank);
   for(genvar row=0;row<64;row=row+1) begin: logical_alias
    assign raw[16+row*8+bank]=words[row];
   end
   assign din[(bank/2)*128+(bank%2==0 ? 64:0) +:64]=swap64(read_q);
   // No reset on the RAM read register. SCRUB clears every backing word and
   // the row-zero prefetch before the existing cleanup acknowledgement.
   always_ff @(posedge clk) if(!write_enable) read_q<=words[raw_prefetch_row];
   always_ff @(posedge clk) if(write_enable)
    words[state==SCRUB ? raw_scrub_row : raw_write_row] <= state==SCRUB ? 64'd0 : in_data_q;
  end
 endgenerate
 always_ff @(posedge clk) begin
  if(state==SCRUB && reset_branches_ready) begin
   if(scrub_idx<16) raw_head[scrub_idx[3:0]]<=0;
   else if(scrub_idx>=528 && scrub_idx<544) raw_tail[scrub_idx[3:0]]<=0;
  end else if(rst_main_n && !abort_now && state==COLLECT && collect_consume) begin
   if(idx<16) raw_head[idx[3:0]]<=in_data_q;
   else if(idx>=528 && idx<544) raw_tail[idx[3:0]]<=in_data_q;
  end
 end
 // Eight fixed-width lanes preserve all 512 bits of each original write.
 // ERECORD and EPLAIN consume the row prepared on the preceding clock edge.
 generate
  for(genvar lane=0;lane<8;lane=lane+1) begin: plain_payload_banks
   (* ramstyle = "M20K" *) logic [63:0] words[0:63];
   logic [63:0] read_q;
   assign plain_read_lanes[lane*64+:64]=read_q;
   for(genvar row=0;row<64;row=row+1) begin: logical_alias
    assign plain[row][lane*64+:64]=words[row];
   end
   always_ff @(posedge clk) begin
    if(plain_write_enable)
     words[state==SCRUB ? scrub_idx[5:0] : chunk] <= state==SCRUB ? 64'd0 : dout[lane*64+:64];
    if(!plain_write_enable) read_q<=words[plain_prefetch_row];
   end
  end
 endgenerate
 // Counter priorities exactly mirror every original pwi assignment.
 // Address metadata adds no payload/key storage or publication authority.
 always_ff @(posedge clk or negedge rst_main_n) begin
  if(!rst_main_n) read_pointer_q<=9'd1;
  else if(!abort_now) begin
   if(state==ERECORD && er) read_pointer_q<=9'd1;
   else if(state==EPLAIN && edr && pwi!=9'd511)
    read_pointer_q<=read_pointer_q+9'd1;
  end
 end
endmodule
