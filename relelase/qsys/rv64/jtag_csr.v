module jtag_csr (/*AUTOARG*/
   // Outputs
   custom_boot, debug_dmactiveAck, debug_systemjtag_reset,
   jtag_enable, jtag_length, tdi_vector, tms_vector, avmm_waitrequest,
   avmm_readdata, avmm_readdatavalid,
   // Inputs
   sys_clk, sys_rst, csr_clk, csr_rst, debug_dmactive, tdo_vector,
   jtag_done, avmm_writedata, avmm_poison, avmm_address, avmm_write,
   avmm_read, avmm_byteenable
   );
   input sys_clk;
   input sys_rst;
   
   input csr_clk;
   input csr_rst;

   output custom_boot;
   output debug_dmactiveAck;
   output debug_systemjtag_reset;
   input  debug_dmactive;

   output jtag_enable;
   output [31:0] jtag_length;
   output [31:0] tdi_vector;
   output [31:0] tms_vector;

   input [31:0] tdo_vector;
   input jtag_done;
   
   output 	avmm_waitrequest;
   output 	 avmm_readdatavalid;
   output [31:0] avmm_readdata;
   input [31:0]  avmm_writedata;
   input 	 avmm_poison;
   input [23:0]  avmm_address;
   input 	 avmm_write;
   input 	 avmm_read;
   input [3:0] 	 avmm_byteenable;

   wire clk     = csr_clk;
   wire reset_n = ~csr_rst;

   reg debug_dmactiveAck;
   always @(posedge clk)
      debug_dmactiveAck <= debug_dmactive;

   wire [17:0] address = avmm_address[17:0];
   localparam CTRL_REG = 'h04;
   localparam STS_REG  = 'h08;

   localparam JTAG_LEN = 'h0C;
   localparam TMS_ADDR = 'h10;
   localparam TDX_ADDR = 'h14;

   reg [31:0] jtag_length;
   reg [31:0] tdi_vector;
   reg [31:0] tms_vector;

   reg [31:0] ctrl;

   reg jtag_done_reg;
   wire [31:0] sts;
   assign sts[0]    = jtag_done_reg;
   assign sts[31:1] = 'h0;

   assign debug_systemjtag_reset = ctrl[31];
   assign custom_boot            = ctrl[30];
   assign jtag_enable            = ctrl[0];

   reg jtag_enable_d;
   reg jtag_done_d;
   always @(posedge clk) begin
      jtag_enable_d <= jtag_enable;
      jtag_done_d   <= jtag_done;
   end
   always @(posedge clk)
   begin
      if (jtag_enable_d == 1'b0 && jtag_enable == 1'b1) begin
         jtag_done_reg <= 1'b0;
      end
      if (jtag_done_d == 1'b0 && jtag_done == 1'b1) begin
         jtag_done_reg <= 1'b1;
      end
   end

   //Write logic
   always @(posedge clk) begin
      if (avmm_write && (address == CTRL_REG)) begin
         ctrl       <= avmm_writedata[31:0];
      end
      if (avmm_write && (address == TDX_ADDR)) begin
         tdi_vector <= avmm_writedata[31:0];
      end
      if (avmm_write && (address == TMS_ADDR)) begin
         tms_vector <= avmm_writedata[31:0];
      end
      if (avmm_write && (address == JTAG_LEN)) begin
         jtag_length <= avmm_writedata[31:0];
      end
   end

   //Read logic
   logic [31:0] avmm_readdata;
   always @(posedge clk) begin
      avmm_readdata <=
         address == TDX_ADDR ? tdo_vector  :
         address == TMS_ADDR ? tms_vector  :
         address == JTAG_LEN ? jtag_length :
         address == CTRL_REG ? ctrl :
         address == STS_REG  ? sts : 32'h0;
   end 


//Control Logic
enum int unsigned { IDLE = 0,WRITE = 2, READ = 4 } state, next_state;

always_comb begin : next_state_logic
   next_state = IDLE;
      case(state)
      IDLE    : begin 
                   if( avmm_write ) begin
                       next_state = WRITE;
                   end
                   else begin
                     if (avmm_read) begin  
                       next_state = READ;
                     end
                     else begin
                       next_state = IDLE;
                     end
                   end 
                end
      WRITE     : begin
                   next_state = IDLE;
                end
      READ      : begin
                   next_state = IDLE;
                end
      default : next_state = IDLE;
   endcase
end


logic avmm_waitrequest;
logic avmm_readdatavalid;
always_comb begin
   case(state)
   IDLE    : begin
               avmm_waitrequest  = 1'b1;
               avmm_readdatavalid= 1'b0;
             end
   WRITE     : begin 
               avmm_waitrequest  = 1'b0;
               avmm_readdatavalid= 1'b0;
             end
   READ     : begin 
               avmm_waitrequest  = 1'b0;
               avmm_readdatavalid= 1'b1;
             end
   default : begin 
               avmm_waitrequest  = 1'b1;
               avmm_readdatavalid= 1'b0;
             end
   endcase
end

always_ff@(posedge clk) begin
   if(~reset_n)
      state <= IDLE;
   else
      state <= next_state;
end

endmodule // jtag_csr
