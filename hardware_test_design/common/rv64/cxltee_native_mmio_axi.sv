// Rocket uncached MMIO -> protected 32-bit native controller.
// One outstanding transaction; AXI ownership survives policy closure. Invalid
// writes consume AWLEN+1 beats (WLAST is checked, never used as a drain count).
// Canonical reads expose only the controller's nonsecret status/result view;
// exact REVOKE/ACK commands remain serviceable after authority closes.
module cxltee_native_mmio_axi #(parameter bit ENABLE=1'b0)(
 input logic clk,rst_n,admission_enable,accept_enable,
 input logic awvalid,output logic awready,input logic[34:0] awaddr,input logic[3:0] awid,input logic[7:0] awlen,input logic[2:0] awsize,input logic[1:0] awburst,
 input logic wvalid,output logic wready,input logic[63:0] wdata,input logic[7:0] wstrb,input logic wlast,
 output logic bvalid,input logic bready,output logic[3:0] bid,output logic[1:0] bresp,
 input logic arvalid,output logic arready,input logic[34:0] araddr,input logic[3:0] arid,input logic[7:0] arlen,input logic[2:0] arsize,input logic[1:0] arburst,
 output logic rvalid,input logic rready,output logic[3:0] rid,output logic[63:0] rdata,output logic[1:0] rresp,output logic rlast,
 output logic claim_aw,claim_ar,busy,cfg_write,cfg_read,output logic[11:0] cfg_address,output logic[31:0] cfg_writedata,output logic[3:0] cfg_byteenable,input logic cfg_ready,input logic[31:0] cfg_readdata
);

 localparam logic[34:0] MMIO_BASE=35'h47ffc0000,MMIO_END=35'h480000000;
 localparam logic[34:0] NATIVE_BASE=35'h47fff0800,NATIVE_END=35'h47fff0a00;
 typedef enum logic[2:0]{IDLE,WRITE_DRAIN,WRITE_CSR,WRITE_RESP,READ_CSR,READ_RESP} state_t;
 state_t state;
 logic[3:0] saved_id;logic[8:0] remaining;logic[11:0] address;
 logic protocol_ok,permitted,upper_lane;logic[31:0] write_word;
 logic[1:0] response;logic[63:0] read_word;
 wire aw_native=awaddr>=NATIVE_BASE&&awaddr<NATIVE_END;
 wire ar_native=araddr>=NATIVE_BASE&&araddr<NATIVE_END;
 // Consume the native window even in disabled profiles. All discarded high
 // nibble aliases go to this error path, never to legacy/trust CSR decode.
 assign claim_aw=(awaddr>=MMIO_BASE&&awaddr<MMIO_END)&&
                 ((awaddr[15:12]!=0)||aw_native);
 assign claim_ar=(araddr>=MMIO_BASE&&araddr<MMIO_END)&&
                 ((araddr[15:12]!=0)||ar_native);
 assign busy=state!=IDLE;
 assign awready=state==IDLE&&accept_enable&&claim_aw;
 assign arready=state==IDLE&&accept_enable&&claim_ar&&!awvalid;
 assign wready=state==WRITE_DRAIN;
 assign bvalid=state==WRITE_RESP;assign bid=saved_id;assign bresp=response;
 assign rvalid=state==READ_RESP;assign rid=saved_id;assign rdata=read_word;
 assign rresp=response;assign rlast=remaining==1;
 wire housekeeping=address==0&&(write_word==2||write_word==8);
 wire write_allowed=protocol_ok&&((permitted&&admission_enable)||housekeeping);
 assign cfg_write=state==WRITE_CSR&&write_allowed;
 assign cfg_read=state==READ_CSR&&protocol_ok;
 assign cfg_address=address;assign cfg_writedata=write_word;assign cfg_byteenable=4'hf;
 always_ff @(posedge clk or negedge rst_n)begin
  if(!rst_n)begin state<=IDLE;saved_id<=0;remaining<=0;address<=0;
   protocol_ok<=0;permitted<=0;upper_lane<=0;write_word<=0;response<=0;read_word<=0;
  end else begin
   // A closed interval cannot be hidden by reopening before CSR issue.
   if(busy&&!admission_enable)permitted<=0;
   case(state)
    IDLE:if(awvalid&&awready)begin
     state<=WRITE_DRAIN;saved_id<=awid;remaining<={1'b0,awlen}+9'd1;
     address<={3'b0,awaddr[8:0]};upper_lane<=awaddr[2];permitted<=admission_enable;
     protocol_ok<=ENABLE&&aw_native&&awaddr[1:0]==0&&awlen==0&&awsize==2&&awburst==1;
    end else if(arvalid&&arready)begin
     state<=READ_CSR;saved_id<=arid;remaining<={1'b0,arlen}+9'd1;
     address<={3'b0,araddr[8:0]};upper_lane<=araddr[2];
     protocol_ok<=ENABLE&&ar_native&&araddr[1:0]==0&&arlen==0&&arsize==2&&arburst==1;
    end
    WRITE_DRAIN:if(wvalid&&wready)begin
     remaining<=remaining-1;
     if(remaining==1)begin
      write_word<=upper_lane?wdata[63:32]:wdata[31:0];
      protocol_ok<=protocol_ok&&wlast&&(wstrb==(upper_lane?8'hf0:8'h0f));
      state<=WRITE_CSR;
     end
    end
    WRITE_CSR:if(!write_allowed||cfg_ready)begin
     response<=write_allowed?2'b00:2'b10;state<=WRITE_RESP;
    end
    WRITE_RESP:if(bready)state<=IDLE;
    READ_CSR:if(!protocol_ok||cfg_ready)begin
     read_word<=!protocol_ok?64'b0:(upper_lane?{cfg_readdata,32'b0}:{32'b0,cfg_readdata});
     response<=protocol_ok?2'b00:2'b10;state<=READ_RESP;
    end
    READ_RESP:if(rready)begin
     remaining<=remaining-1;if(remaining==1)state<=IDLE;
    end
    default:state<=IDLE;
   endcase
  end
 end
endmodule
