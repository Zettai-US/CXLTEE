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


// Copyright 2023 Intel Corporation.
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
// Description: Generic RAM with one read port and one write port
//

module cafu_ram_1r1w (clk,     // input   clock
                      we,      // input   write enable
                      waddr,   // input   write address with configurable width
                      din,     // input   write data with configurable width
                      raddr,   // input   read address with configurable width
                      dout     // output  write data with configurable width
                     );      

parameter BUS_SIZE_ADDR = 4;                  // number of bits of address bus
parameter BUS_SIZE_DATA = 32;                 // number of bits of data bus
parameter GRAM_STYLE    = "no_rw_check";


input                           clk;
input                           we;
input   [BUS_SIZE_ADDR-1:0]     waddr;
input   [BUS_SIZE_DATA-1:0]     din;
input   [BUS_SIZE_ADDR-1:0]     raddr;
output  [BUS_SIZE_DATA-1:0]     dout;

//Add directive to don't care the behavior of read/write same address
(*ramstyle= GRAM_STYLE*) reg [BUS_SIZE_DATA-1:0] ram [(2**BUS_SIZE_ADDR)-1:0];

reg [BUS_SIZE_DATA-1:0] dout;
reg [BUS_SIZE_DATA-1:0] ram_dout;
/*synthesis translate_off */
reg                     driveX;         // simultaneous access detected. Drive X on output
/*synthesis translate_on */


always @(posedge clk)
     begin
           if (we)
             ram[waddr]<=din;  // synchronous RAM write

            ram_dout<= ram[raddr];
            dout    <= ram_dout;
                                            /*synthesis translate_off */
            if(driveX)
                 dout    <= 'hx;
            if(raddr==waddr && we)
                    driveX <= 1;
            else    driveX <= 0;            /*synthesis translate_on */
     end


endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "g5/7VY7gjafKVXE3awRDT/zv+QCaNd2c5JJEP7vaAZPhdgilbvs96w/N6lQnzrsWh7Qnn7bI8PxEv1Vo3YmQKIVeBVMJ90StaLVoq7u7YauYrESeokzc97BKf2LVC21hO5NX3WPi5MYYbRcLzcb1cSX+B81yMOcd6pFih2NiLk4CFhOyd2WbbMEc4+PCx3UIKzAzQ90wwUajaaWN9YWaQJq1CYPcX9edSp8c0X8cWp3B+/O2iER3oW5x4SilYwWqAagyvAN3HImgbCeVW47n/uxoK59OcR+ZS8it6Lrj0UvwUr9n8kl50rAkLZyB3vYcj1v3Cinb/Ct4lNniNriFil2CSQEED07SHLiL62CXGksO+lke8URrwUK6ny/SLbx0NM3IstbqXFgxqOoqazxCr6oPOVYQhpl0kgiRs2/Wy+Usb3ipQDPnG7JobCzqu/FOfktgz1DYfSS7799idj3VpUDfEYAPGDpqk4oiCnr8wP8+RIKGl7ySzobmLvxbkTB5ZuBuu0+O48oLpdiL/xciHD2EUrSZ/b0HihTN2hFkfS/pn0Gre8oAIor0A4RPlDbFG4zaQQ/NBoieiWnzlEmOPWqQfsJPi8H8eXje8uFWoqz/G2AHJ09oOX9LtyVuoQxvRp88772okJo+mciOMTjAd6098xfNyqGI3+cl3xMFG7eHXoanS0fTzo3fvheGn6PcZ/RXwb9uL3ieZtT5NMxw3td1ZQj/jydCepTcnELknhrjURJwLk6MQWf4AqrxOSY3hzu0eYPjd/gd1gWGtxd7pancJD0ot5543yKo2tBz7sKQbXeHaCX/EkDgWFsOBr2Z7GG/14sJtfYxQknpTXFnrn2rKnxF3R30iGvPEbJyJ8oPMA2LngqRNw340B/PnIEjpOypmCaUCUD44U02W8jqAuBZr9O655C7LJ+XQvSvovyrupcqEuHGh/OsnqKUOG3TgW1hUqUx7oUxt5Ye/bnlFrOZNYR0wQu9QKsbCYclK3tT1gNsVjX26gha6ViSlNtE"
`endif