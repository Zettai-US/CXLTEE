// (C) 2001-2024 Intel Corporation. All rights reserved.
// Your use of Intel Corporation's design tools, logic functions and other 
// software and tools, and its AMPP partner logic functions, and any output 
// files from any of the foregoing (including device programming or simulation 
// files), and any associated documentation or information are expressly subject 
// to the terms and conditions of the Intel Program License Subscription 
// Agreement, Intel FPGA IP License Agreement, or other applicable 
// license agreement, including, without limitation, that your use is for the 
// sole purpose of programming logic devices manufactured by Intel and sold by 
// Intel or its authorized distributors.  Please refer to the applicable 
// agreement for further details.


// Copyright 2022 Intel Corporation.
//
// THIS SOFTWARE MAY CONTAIN PREPRODUCTION CODE AND IS PROVIDED BY THE
// COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED
// WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
// BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
// WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
// OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
// EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//
///////////////////////////////////////////////////////////////////////

module fifo_sync_1
#(
   parameter DATA_WIDTH = 16,
   parameter FIFO_DEPTH = 16,
   parameter PTR_WIDTH  = 4,
   parameter THRESHOLD  = 10
)
(
  input                  clk,
  input                  reset_n,
  input [DATA_WIDTH-1:0] i_data,
  input                  i_write_enable,
  input                  i_read_enable,
  input                  i_clear_fifo,  // should come from top level set to busy
  
  output logic [DATA_WIDTH-1:0] o_data,
  output logic                  o_empty,
  output logic                  o_full,
  output logic [PTR_WIDTH-1:0]  o_count,
  output logic                  o_thresh
);

logic [DATA_WIDTH-1:0] fifo_ram [FIFO_DEPTH-1:0];

logic [PTR_WIDTH-1:0] write_ptr;
logic [PTR_WIDTH-1:0] read_ptr;


always_comb
begin
    o_empty  = (o_count == 0);
    o_full   = (o_count == (FIFO_DEPTH-1));
    o_thresh = (o_count > (THRESHOLD-1));
end


always_ff @( posedge clk )
begin
  if( (reset_n == 1'b0) 
    | (i_clear_fifo == 1'b1) ) begin
                               o_count <= 'd0;
  end
  else if( (o_full == 1'b0)
         & (i_write_enable == 1'b1)
         & (o_empty == 1'b0)
         & (i_read_enable == 1'b1) ) begin
                               o_count <= o_count;
  end
  else if( (o_full == 1'b0)
         & (i_write_enable == 1'b1) ) begin
                               o_count <= o_count + 'd1;
  end
  else if( (o_empty == 1'b0)
         & (i_read_enable == 1'b1) ) begin
                               o_count <= o_count - 'd1;
  end
  else                         o_count <= o_count;
end


always_ff @( posedge clk )
begin
  if( (reset_n == 1'b0) 
    | (i_clear_fifo == 1'b1) ) begin
                               o_data <= 'd0;
  end
  else if( (o_empty == 1'b0)
         & (i_read_enable == 1'b1) ) begin
                               o_data <= fifo_ram[read_ptr];
  end
  else                         o_data <= o_data;
end


always_ff @( posedge clk )
begin
  if( (o_full == 1'b0)
    & (i_write_enable == 1'b1) ) begin
                               fifo_ram[write_ptr] <= i_data;
  end
  else                         fifo_ram[write_ptr] <= fifo_ram[write_ptr];
end


always_ff @( posedge clk )
begin
  if( (reset_n == 1'b0) 
    | (i_clear_fifo == 1'b1) ) begin
                               write_ptr <= 'd0;
  end
  else if( (o_full == 1'b0)
         & (i_write_enable == 1'b1) ) begin  
                               write_ptr <= write_ptr + 'd1;
  end
  else                         write_ptr <= write_ptr;
end


always_ff @( posedge clk )
begin
  if( (reset_n == 1'b0) 
    | (i_clear_fifo == 1'b1) ) begin
                               read_ptr <= 'd0;
  end
  else if( (o_empty == 1'b0)
         & (i_read_enable == 1'b1) ) begin  
                               read_ptr <= read_ptr + 'd1;
  end
  else                         read_ptr <= read_ptr;
end

endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "g5/7VY7gjafKVXE3awRDT/zv+QCaNd2c5JJEP7vaAZPhdgilbvs96w/N6lQnzrsWh7Qnn7bI8PxEv1Vo3YmQKIVeBVMJ90StaLVoq7u7YauYrESeokzc97BKf2LVC21hO5NX3WPi5MYYbRcLzcb1cSX+B81yMOcd6pFih2NiLk4CFhOyd2WbbMEc4+PCx3UIKzAzQ90wwUajaaWN9YWaQJq1CYPcX9edSp8c0X8cWp2XM9U1jNpPDsTCEnZeG7wazESjpBumR578+p/OTluyfL2juxEWKwyW2DlypdmshUkwtYZrnjgs2P0HMxQymnJ33IykEPN6PxjFHW+Pj8sjLpkGn5NMRza72Qf3vICEei4r4QwMsiWyH1GDm/PDIfZWAgBdepouUbhZDcWajHfzwnNhXwO3zhRribbfD19rPupYAEATtMMvyhpSkDPpjZW1nSYi9dH2XThpE/I7IN2CRx7P3Gb6s8+9v5oSkeocoTlChIjervexjghFBi6Fp7bL4VIKitjZnPmdpXT7Adj+NLojzsz1RCIXdwzPUCn8Euh2BTPttB9sBbkBrQpb1a0Gi6hjWFRLQPDnctWp8tcUcnusQSxSerB2+/Q6epoX5BA3mgEV/WkPRoGgTXG5wWsxQumX2BVMAC36WgzrAEawPZqNQo8No0Sq58mfDblo2l/8hY1x0kVnkjkqmxV1pjOUwRwfYM8PW05ic0iD/PPtaM72rIXiefGloftJrszYFTNyfBG49GLINKHgVwAqRt9NDqaEaAP18rrb/XWK3hg7peT0h6SnvPxTgE0relC470kGkrpLokm6yI6EtLC5HV8McvKUtUKfOx5ooPpCSPtu3f7kvSFjawO3Unpzj3gHzihosonyQc15qYjryHIYT5Ud/mF/wwIdmnF2ogS7mZJmukz2TaIlPPRFhMm8CyLdzFyj8yaOYNiOwzzCh4CssToyIEkJoOE2Ac4kJKY12j7B4RPaQqHiPVc1KFS1RlXZTPB63LEtOwymnJjPpnWUjzN/"
`endif