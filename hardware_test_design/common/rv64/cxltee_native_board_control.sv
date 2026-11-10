// Simulation-qualified protected owner CSR mailbox. Byte addresses are word*4.
// Command 4 INSTALL, 1 RESERVE, 2 REVOKE, 8 ACK_RESULT. Full strobes only.
// Status: installed[0],busy[1],result[2],success[3],quarantine[4],cmd_error[5].
// Both resets invalidate local authority; neither reset owns provider mappings.
module cxltee_native_board_control #(
 parameter logic [63:0] HDM_BASE=0, HDM_BYTES=64'h400000000
)(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,
 input logic lifecycle_revoke,
 input logic cfg_write,cfg_read,input logic [11:0] cfg_address,
 input logic [31:0] cfg_writedata,input logic [3:0] cfg_byteenable,
 output logic cfg_ready,output logic [31:0] cfg_readdata,
 output logic context_valid,input logic context_ready,
 output logic installed,revoke,cfg_secrets_scrubbed,
 output logic [63:0] generation,reservation_id,session_id,input_addr,cipher_addr,tag_addr,
 output logic [1023:0] expected_header,output logic [255:0] k1_key,k2_key,
 output logic [95:0] native_nonce,
 input logic endpoint_busy,endpoint_cleanup_done,endpoint_quarantined,
 input logic result_valid,result_success,input logic [63:0] result_id,input logic [7:0] result_error
);
 logic [31:0] stage[0:67], payload[0:67];logic [67:0] written;
 logic req,ack,req1,req2,ack1,ack2,urgent,urgent1,urgent2,life_cfg1,life_cfg2;
 logic [3:0] command;
 logic await_reserve_result;logic snapshot_valid;logic command_error;logic [63:0] floor_id;logic floor_seen;
 logic [5:0] status1,status2;
 logic result_toggle,rt1,rt2,rt_seen,result_ack,result_ack1,result_ack2;
 wire result_pending=result_toggle!=result_ack2;logic [72:0] result_payload,result_snapshot;
 wire reset_n=cfg_rst_n&&hdm_rst_n;
 logic cfg_reset_n,hdm_reset_n;
 reset_sync cfg_reset(.clk(cfg_clk),.rst_n_async(reset_n),.rst_n_sync(cfg_reset_n));
 reset_sync hdm_reset(.clk(hdm_clk),.rst_n_async(reset_n),.rst_n_sync(hdm_reset_n));
 wire pending=req!=ack2;
 wire [63:0] pg={payload[3],payload[2]},pr={payload[5],payload[4]},ps={payload[7],payload[6]};
 wire [63:0] pi={payload[9],payload[8]},pc={payload[11],payload[10]},pt={payload[13],payload[12]};
 wire [64:0] ie={1'b0,pi}+65'd4352,ce={1'b0,pc}+65'd4096,te={1'b0,pt}+65'd4096;
 wire [64:0] limit={1'b0,HDM_BASE}+{1'b0,HDM_BYTES};
 wire addr_ok=pi!=0&&pc!=0&&pt!=0&&pi[5:0]==0&&pc[11:0]==0&&pt[11:0]==0&&
   pi[63:52]==0&&pc[63:52]==0&&pt[63:52]==0&&!ie[64]&&!ce[64]&&!te[64]&&
   ie<=65'h10000000000000&&ce<=65'h10000000000000&&te<=65'h10000000000000&&
   pc>=HDM_BASE&&pt>=HDM_BASE&&ce<=limit&&te<=limit&&
   (ce<={1'b0,pt}||te<={1'b0,pc})&&(ie<={1'b0,pc}||ce<={1'b0,pi})&&(ie<={1'b0,pt}||te<={1'b0,pi});
 // A fresh HDM revoke edge requests a cfg scrub. The bundled secret banks
 // remain stable through command ACK; cfg acknowledges scrub only after both
 // banks are actually zero and no command payload remains outstanding.
 logic cfg_arrays_zero;
 // This is a real two-flop control synchronizer, not a CE data capture.
 (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS; -name SYNCHRONIZATION_REGISTER_CHAIN_LENGTH 2" *)
 logic arrays_zero1;
 (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
 logic arrays_zero2;
 logic [67:0] stage_zero_q,payload_zero_q,stage_zero_d,payload_zero_d;
 // Preserve the source-clock boundary; only its registered Q crosses domains.
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic cfg_arrays_zero_registered;
 logic scrub_req,scrub_req_cfg1,scrub_req_cfg2,scrub_ack_cfg,scrub_ack1,scrub_ack2,revoke_seen;
 wire scrub_pending=scrub_req!=scrub_ack2;
 always_comb begin
  cfg_arrays_zero=1;
  for(integer i=0;i<68;i++)cfg_arrays_zero&=(stage[i]==0)&&(payload[i]==0);
 end
 assign cfg_secrets_scrubbed=arrays_zero2&&!scrub_pending&&!(revoke&&!revoke_seen);
 logic install_complete,reserve_complete;
 always_comb begin
 install_complete=written[2]&&written[3]&&written[6]&&written[7];
 for(integer i=28;i<36;i++)install_complete&=written[i];
 reserve_complete=1;
 for(integer i=2;i<15;i++)reserve_complete&=written[i];
 for(integer i=16;i<19;i++)reserve_complete&=written[i];
 for(integer i=20;i<28;i++)reserve_complete&=written[i];
 for(integer i=36;i<68;i++)reserve_complete&=written[i];
 end
 // Mirror the exact bank updates as zero-value metadata.  The source status
 // uses NEXT metadata, so it equals the original post-edge bank reduction
 // without adding a cfg cycle.  The original arrays and local ACK reduction
 // retain their existing owner and priority.
 always_comb begin
  stage_zero_d=stage_zero_q;
  payload_zero_d=payload_zero_q;
  if(!pending)payload_zero_d='1;
  if(life_cfg2||(scrub_req_cfg2!=scrub_ack_cfg))begin
   stage_zero_d='1;
  end else if(cfg_write)begin
   if(cfg_address[1:0]!=0||cfg_byteenable!=15)begin
    // The complete write is rejected; partial byteenables do not modify a bank.
   end else if(cfg_address==0)begin
    if(cfg_writedata==2)begin
     stage_zero_d='1;
    end else if(cfg_writedata==8)begin
     // Result acknowledgement changes neither bank.
    end else if(pending||await_reserve_result||status2[1]||status2[4]||snapshot_valid||(rt2!=rt_seen))begin
     // Blocked command: retain stage metadata.
    end else if((cfg_writedata==4&&install_complete)||(cfg_writedata==1&&reserve_complete&&!urgent))begin
     // Copy OLD stage, then clear stage; this overrides the default payload clear.
     payload_zero_d=stage_zero_q;
     stage_zero_d='1;
    end
   end else if(cfg_address[11:2]<68&&!pending&&!await_reserve_result&&!status2[1])begin
    stage_zero_d[cfg_address[8:2]]=(cfg_writedata==0);
   end
  end
 end
 always_ff @(posedge cfg_clk or negedge cfg_reset_n)begin
  if(!cfg_reset_n)begin
   stage_zero_q<='1;payload_zero_q<='1;
   // Both banks are zero immediately on reset, even when cfg_clk is stopped.
   cfg_arrays_zero_registered<=1'b1;
  end else begin
   stage_zero_q<=stage_zero_d;payload_zero_q<=payload_zero_d;
   cfg_arrays_zero_registered<=(&stage_zero_d)&&(&payload_zero_d);
  end
 end
 assign cfg_ready=1;
 always_comb begin
 cfg_readdata=0;
 case(cfg_address[11:2])
 1:cfg_readdata={26'b0,command_error,status2[4],result_snapshot[72],snapshot_valid,(pending||status2[1]||await_reserve_result),status2[0]};
 68:cfg_readdata=result_snapshot[31:0];69:cfg_readdata=result_snapshot[63:32];70:cfg_readdata={24'b0,result_snapshot[71:64]};
 default:cfg_readdata=0;
 endcase
 end
 // Payload is held unchanged from req until ack; consumers sample only after
 // two synchronizer stages. Result payload similarly holds until next result.
 always_ff @(posedge cfg_clk or negedge cfg_reset_n) begin
 if(!cfg_reset_n)begin
  scrub_req_cfg1<=0;scrub_req_cfg2<=0;scrub_ack_cfg<=0;life_cfg1<=0;life_cfg2<=0;await_reserve_result<=0;req<=0;ack1<=0;ack2<=0;urgent<=0;command<=0;written<=0;command_error<=0;
  status1<=0;status2<=0;rt1<=0;rt2<=0;rt_seen<=0;result_ack<=0;result_snapshot<=0;snapshot_valid<=0;
  for(integer i=0;i<68;i++)begin stage[i]<=0;payload[i]<=0;end
 end else begin
  scrub_req_cfg1<=scrub_req;scrub_req_cfg2<=scrub_req_cfg1;
  if(scrub_req_cfg2!=scrub_ack_cfg&&cfg_arrays_zero&&!pending)scrub_ack_cfg<=scrub_req_cfg2;
  ack1<=ack;ack2<=ack1;life_cfg1<=lifecycle_revoke;life_cfg2<=life_cfg1;
  status1<={1'b0,endpoint_quarantined,1'b0,(result_toggle!=0),endpoint_busy,installed};status2<=status1;
  rt1<=result_toggle;rt2<=rt1;
  if(rt2!=rt_seen)begin result_snapshot<=result_payload;snapshot_valid<=1;rt_seen<=rt2;end
  if(!pending)for(integer i=0;i<68;i++)payload[i]<=0;
  if(life_cfg2||(scrub_req_cfg2!=scrub_ack_cfg))begin
   written<=0;for(integer i=0;i<68;i++)stage[i]<=0;
   if(cfg_write)begin
    // Result acknowledgment is housekeeping, never key/context admission.
    if(cfg_address==0&&cfg_byteenable==15&&cfg_writedata==8&&snapshot_valid)begin
     result_snapshot<=0;snapshot_valid<=0;result_ack<=rt_seen;await_reserve_result<=0;command_error<=0;
    end else command_error<=1;
   end
  end else if(cfg_write)begin
   if(cfg_address[1:0]!=0||cfg_byteenable!=15)command_error<=1;
   else if(cfg_address==0)begin
    if(cfg_writedata==2)begin urgent<=1;written<=0;for(integer i=0;i<68;i++)stage[i]<=0;end
    else if(cfg_writedata==8)begin
     if(snapshot_valid)begin result_snapshot<=0;snapshot_valid<=0;result_ack<=rt_seen;await_reserve_result<=0;command_error<=0;end
     else command_error<=1;
    end
    else if(pending||await_reserve_result||status2[1]||status2[4]||snapshot_valid||(rt2!=rt_seen))command_error<=1;
    else if((cfg_writedata==4&&install_complete)||(cfg_writedata==1&&reserve_complete&&!urgent))begin
     command<=cfg_writedata[3:0];if(cfg_writedata==1)await_reserve_result<=1;for(integer i=0;i<68;i++)begin payload[i]<=stage[i];stage[i]<=0;end
     written<=0;req<=!req;command_error<=0;if(cfg_writedata==4)urgent<=0;
    end else command_error<=1;
   end else if(cfg_address[11:2]<68&&!pending&&!await_reserve_result&&!status2[1])begin
    stage[cfg_address[8:2]]<=cfg_writedata;written[cfg_address[8:2]]<=1;
   end else command_error<=1;
  end
 end
 end
 assign revoke=urgent2||lifecycle_revoke;
 always_ff @(posedge hdm_clk or negedge hdm_reset_n)begin
 if(!hdm_reset_n)begin
 req1<=0;req2<=0;ack<=0;urgent1<=0;urgent2<=0;installed<=0;context_valid<=0;
 generation<=0;reservation_id<=0;session_id<=0;input_addr<=0;cipher_addr<=0;tag_addr<=0;
 expected_header<=0;k1_key<=0;k2_key<=0;native_nonce<=0;floor_id<=0;floor_seen<=0;
 scrub_req<=0;scrub_ack1<=0;scrub_ack2<=0;revoke_seen<=0;arrays_zero1<=0;arrays_zero2<=0;
 result_toggle<=0;result_payload<=0;result_ack1<=0;result_ack2<=0;
 end else begin
 arrays_zero1<=cfg_arrays_zero_registered;arrays_zero2<=arrays_zero1;
 scrub_ack1<=scrub_ack_cfg;scrub_ack2<=scrub_ack1;revoke_seen<=revoke;
 if(revoke&&!revoke_seen&&!scrub_pending)scrub_req<=!scrub_req;
 req1<=req;req2<=req1;urgent1<=urgent;urgent2<=urgent1;
 result_ack1<=result_ack;result_ack2<=result_ack1;
 if(result_valid&&!result_pending)begin result_payload<={result_success,result_error,result_id};result_toggle<=!result_toggle;end
 if(revoke)begin installed<=0;context_valid<=0;k1_key<=0;k2_key<=0;expected_header<=0;native_nonce<=0;end
 if(context_valid&&context_ready)begin context_valid<=0;ack<=req2;k1_key<=0;expected_header<=0;native_nonce<=0;end
 if(req2!=ack&&!context_valid&&!result_pending)begin
  if(command==4&&!scrub_pending&&pg!=0&&ps!=0&&!lifecycle_revoke&&!endpoint_busy&&endpoint_cleanup_done&&!endpoint_quarantined)begin
   generation<=pg;session_id<=ps;
   for(integer i=0;i<8;i++)k2_key[255-i*32 -:32]<=payload[28+i];
   installed<=1;ack<=req2;
  end else if(command==1&&installed&&!revoke&&!scrub_pending&&!endpoint_busy&&!endpoint_quarantined&&pg==generation&&ps==session_id&&addr_ok&&payload[14]==4096&&(!floor_seen||pr>floor_id))begin
   reservation_id<=pr;input_addr<=pi;cipher_addr<=pc;tag_addr<=pt;context_valid<=1;
   for(integer i=0;i<8;i++)k1_key[255-i*32 -:32]<=payload[20+i];
   for(integer i=0;i<32;i++)expected_header[1023-i*32 -:32]<=payload[36+i];
   native_nonce<={payload[16],payload[17],payload[18]};floor_id<=pr;floor_seen<=1;
  end else begin
   ack<=req2;result_payload<={1'b0,8'h01,pr};result_toggle<=!result_toggle;
   if(command==1&&(!floor_seen||pr>floor_id))begin floor_id<=pr;floor_seen<=1;end
  end
 end
 end
 end
endmodule
