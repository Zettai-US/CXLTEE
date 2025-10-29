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

/*  Page 603 of CXL 2.0 Spec

PatternSize: Defines what size (in bytes) of P or B to use starting from 
least significant byte. As an example, if this is programmed to 3b011, 
only the lower 3 bytes of P or B registers will be used as a pattern. 
This will be programmed consistently with the ByteMask field and the base
address.
*/

module pattern_reduce_by_pattern_size
(
   input [2:0]           pattern_size_reg_in,
   input [31:0]          pattern_in,

   output logic [31:0]   pattern_out
);


always_comb
begin
  case( pattern_size_reg_in )
    // 3'b100 : pattern_out = pattern_in;
    3'b011  : pattern_out = {8'd0, pattern_in[23:0]};
    3'b010  : pattern_out = {16'd0, pattern_in[15:0]};
    3'b001  : pattern_out = {24'd0, pattern_in[7:0]};
    3'b000  : pattern_out = 32'd0;
    default : pattern_out = pattern_in;
  endcase
end



endmodule


`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "g5/7VY7gjafKVXE3awRDT/zv+QCaNd2c5JJEP7vaAZPhdgilbvs96w/N6lQnzrsWh7Qnn7bI8PxEv1Vo3YmQKIVeBVMJ90StaLVoq7u7YauYrESeokzc97BKf2LVC21hO5NX3WPi5MYYbRcLzcb1cSX+B81yMOcd6pFih2NiLk4CFhOyd2WbbMEc4+PCx3UIKzAzQ90wwUajaaWN9YWaQJq1CYPcX9edSp8c0X8cWp0fVR16HvOm+WEIZlYfeZvkaIh3rCdFvABlRL2SM6/3p1wDDlzTpi/N9aG8DB2rioTvakdNtHxSChbcqhGmQCsVFVBkW0YkDIMqocHU3pDJdgu2U2bISQLORhUCMremfYgS42n5AYWTjxhBVJw1yXprUgiSpxRyPqjrc8tc/QqUoysBMFEK6M4Fl4tbZEtBUydelZ7qzdZKOrMKdeVRvjkKGJd8cyDl8PkXOXBEGKYMTK4IYvBIU9dkUCPjK69MJ56rM6t86r9ec3CeFa4+5ivsnqdhu7INGQyDYB9Z6cbMBZkxZuwazi/FmBRpyIAbOPM/QJegdaD9L6B85+8kvaSRe6rLNWvUVO4ADFrfhFDfWJ4VNU6QkVgyttUPWSSpbRK/i/NBaaZ/myI847C6FuIVoa8EDKHHeV7smtFH3u81Kt5Ux6nyVN8gDOz3gTnXmV7gamoZG42KSqk7fxcw3TyWseWipmhpDoNdztY6jbS9QbopmLr9h3JBZe3+20HGwwViW5ooos96McSypWO73/S5lSqOKnigMV5KGCO4ecPQfVyHl3IId1sqlOOa/+JcvBU6erNAnlwK1Ee3Ty0PlOmu9tLiCMY7G+qwYhSea+MHeLYlcKb62qe1FIPa7yNSgSyRg3IyFgNQo3VpGCEaxUm58VaBLsPbhDudGBrtFIx38NpX9Uq1GwYy3ekLZfziJUStNiTaS8oWmXbpm746+uIxNpmi0zvpxXMuvp30qiY7dX9/WpujPPFzctq0Bvb3BiWkigQk2Jb1LLfesvos6Wzj"
`endif