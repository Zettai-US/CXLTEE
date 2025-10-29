module VerilogJtagSerial # (
   parameter integer C_TCK_CLOCK_RATIO = 8
)
(
   input  wire           clk        ,
   input  wire           reset      ,
   input  wire           ce         ,
   output wire [15  : 0 ] dbg       ,
   input  wire           enable     ,
   output reg            done       ,
   input  wire [31 : 0 ] length     ,
   input  wire [31 : 0 ] tms_vector ,
   input  wire [31 : 0 ] tdi_vector ,
   output wire [31 : 0 ] tdo_vector ,
   output wire           tck        ,
   output wire           tms        ,
   output wire           tdi        ,
   input  wire           tdo       
);

   localparam  IDLE = 3'b001 ,
               TCKL = 3'b010 ,
               TCKH = 3'b100 ;           

   reg [ 2:0]   state, next_state;
   reg          enable_d;
   wire         enable_red;
   reg          tck_en;
   reg          tck_i;
   reg          done_i;
   reg [ 7:0]   tck_count;
   reg [31:0]   bit_count;
   reg [31:0]   tms_output;
   reg [31:0]   tdi_output;
   reg [31:0]   tdo_capture;
   
   reg [0:0]    tdo_buffer [31:0];
   reg [4:0]    index;
   
   wire         tck_pulse;
   wire [31:0] tdo_capture2;
   
   always @(posedge clk) begin
      if (reset == 1'b1) begin
         state    <= IDLE;
         enable_d <= 1'b0;
      end else if (ce) begin
         state    <= next_state;
         enable_d <= enable;
      end
   end
   
   assign enable_red = enable && !enable_d;
   
   always @(state or enable_red or bit_count or tck_pulse) begin 
      next_state = state;
      tck_en     = 1'b0;
      done_i     = 1'b0;
      case (state)
         IDLE : begin
            if (enable_red == 1'b1) begin
               next_state = TCKL;
               tck_en      = 1'b1;
            end
         end
         
         TCKL : begin
            tck_en     = 1'b1;
            if (tck_pulse == 1'b1) begin
               next_state = TCKH;
            end else begin
               next_state = TCKL;
            end 
         end
         
         TCKH : begin
            tck_en     = 1'b1;
            if (tck_pulse == 1'b1) begin
               if (bit_count == 0) begin
                  next_state = IDLE;
                  done_i     = 1'b1;
               end else begin
                  next_state = TCKL;
               end
            end else begin
               next_state = TCKH;
            end 
         end
         
         default : begin
            next_state = IDLE;
         end
      endcase
   end
   
   always @(posedge clk) begin
      if (reset == 1'b1) begin
         tck_count <= 0;
         bit_count <= 0;
         index     <= 0;
      end else if (ce) begin
         if (enable_red == 1'b1) begin
            tck_count <= 0;
            bit_count <= length-1;
            index     <= 0;
         end else if (tck_en == 1'b1) begin
            if (tck_count == (C_TCK_CLOCK_RATIO/2)-1) begin
               tck_count <= 0;
            end else begin
               tck_count <= tck_count + 1;
            end
            //
            if (state == TCKH && tck_pulse) begin
               bit_count <= bit_count - 1;
               index     <= index + 1;
            end
         end
      end
   end
   
   assign tck_pulse = (tck_count == (C_TCK_CLOCK_RATIO/2)-1) ? 1'b1 : 1'b0;

   assign dbg[3:0]  = state;
   assign dbg[15:8] = tck_count;

   always @(posedge clk) begin
      if (reset == 1'b1) begin
         tck_i       <= 1'b0;
         tms_output  <= 0;
         tdi_output  <= 0;
         tdo_capture <= 0;
         done        <= 1'b0;
      end else if (ce) begin
         done <= done_i;
         if (enable_red == 1'b1) begin
            tck_i       <= 1'b0;
            tms_output  <= tms_vector;
            tdi_output  <= tdi_vector;
            tdo_capture <= 0;
         end else if (tck_en == 1'b1) begin
            if (tck_pulse == 1'b1) begin
               tck_i <= ~tck_i;
               if (state == TCKH) begin
                  tms_output  <= {1'b0, tms_output[31:1]};
                  tdi_output  <= {1'b0, tdi_output[31:1]};
                  tdo_capture <= {tdo_capture[30:0], tdo};
               end else begin
                  tdo_buffer[index] <= tdo;
               end
            end
         end else begin
            tms_output <= 0;
            tdi_output <= 0;
         end
      end
   end
   
   
genvar i;

generate 
    for (i=0; i < 32; i = i + 1) begin : array
        assign tdo_capture2[i] = tdo_buffer[i];
    end
endgenerate

assign tms = tms_output[0];
assign tdi = tdi_output[0];
assign tck = tck_i;
assign tdo_vector = tdo_capture2;
endmodule
