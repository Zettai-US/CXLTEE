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

module afu_ate_comparator #( parameter DATA_WIDTH = 512'd512  )(
   input                             rtl_clk,
   input           [DATA_WIDTH-1:0]  dataa,
   input           [DATA_WIDTH-1:0]  datab,
   input     logic                   enable,
   output    logic                   eq
   );

 
 generate  
      if(DATA_WIDTH < 4) begin
          always @(posedge rtl_clk) begin
            if(!enable) begin
               eq <= 1'b0;
             end
             else begin
               eq <= (dataa == datab);
             end
          end
        end else begin
          localparam WIDTH_BY_4=DATA_WIDTH/4;
          wire eq0,eq1,eq2,eq3;
          afu_ate_comparator #(.DATA_WIDTH(WIDTH_BY_4)) c0 (.rtl_clk(rtl_clk),
                                                       .dataa(dataa[WIDTH_BY_4-1:0]),
                                                       .datab(datab[WIDTH_BY_4-1:0]),
                                                       .enable(enable),
                                                       .eq(eq0)
                                                      );
          afu_ate_comparator #(.DATA_WIDTH(WIDTH_BY_4)) c1 (.rtl_clk(rtl_clk),
                                                       .dataa(dataa[2*WIDTH_BY_4-1:WIDTH_BY_4]),
                                                       .datab(datab[2*WIDTH_BY_4-1:WIDTH_BY_4]),
                                                       .enable(enable),
                                                       .eq(eq1)
                                                      );
          afu_ate_comparator #(.DATA_WIDTH(WIDTH_BY_4)) c2 (.rtl_clk(rtl_clk),
                                                       .dataa(dataa[3*WIDTH_BY_4-1:2*WIDTH_BY_4]),
                                                       .datab(datab[3*WIDTH_BY_4-1:2*WIDTH_BY_4]),
                                                       .enable(enable),
                                                       .eq(eq2)
                                                      );
          afu_ate_comparator #(.DATA_WIDTH(WIDTH_BY_4)) c3 (.rtl_clk(rtl_clk),
                                                       .dataa(dataa[4*WIDTH_BY_4-1:3*WIDTH_BY_4]),
                                                       .datab(datab[4*WIDTH_BY_4-1:3*WIDTH_BY_4]),
                                                       .enable(enable),
                                                       .eq(eq3)
                                                      );
        always  @(posedge rtl_clk) begin
           if(!enable) begin
              eq <= 1'b0;
            end
            else begin
              eq <= eq0 & eq1 & eq2 & eq3;
            end
        end                                                               
        end
endgenerate 

    

endmodule

`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "/VXyQUx++dbdtCs/nuE07Mp8M9Xqsb9R6HGCqfywzAotZHPJMKM8vRb5R+4sHFDJb5sYovyy4kKT/q0iT1sDzjJFtOZCp3cWwYEuBDWn2rvVrKj81UCDzZTWmbCzEdPghkXShZInPyq+kH3NrkrjuDdH4PaR9f8YeBeUzx1nbqLujPWnZnnaSfjmjcme6bSup+TzBjjouOUnrJqYx3WDkMUVktY+ruUuzPHiEEhBW0U+3916dcApABsJ2Rgf3VbnU8bxCFIZ7OVZS+lrlZnUB2KSW87AMC5JVSeNc0EJzU6n/j9ng2aaI/wQjqL8qFA9CwqXYTNGf6YB0jYq2+l5xDkhsaQ1ZzT9tWv4tiFiD7sf5jyeStybp/qKQnRR/dccUVkoW0T8QHbQkN7YrPQKz8gLNf2OPTRZb3N3vN7FQSp8peZSNEGfSAHvgo5/4YqahucIH56xiQZRnn6UwSX3bQaobazsdIHBPVQiohzBWYgTNKnvWiAzuTfj5xCic7v42BOXhPZyplAL23Xu0LM6euIPCRbS4PjNhJiCioZwE6FNoIZw2ftlg73RTl3x71CD01/r8/0war+24/jzHhueIkk7LfT1jUjADMxDE/zPBTSeoQsSeXGg1wrCcwkn2my4XAVtQAru9k+q7olwqIeCftiEK+7hn+GrLwUWQ2IRvtwLO6+FimbKUmz+UuVUGEukmpimu8StPaom2zqRhwXGVxbN1ESJQ9o22X1FyEoR3KME4jyKCK6nU5h4OTuVfroeJynt+ecUY21AoGLigjW+ycgAxM/CMS+IW732K9lYViix2W462qC7XiTwrRt+eqW6q6IM5S1s4QciYjLtWoWeyxnqSgM3TVhGNTrbrbMpaZup9QFFiiHTVYaYZiatTEKTrIbtXAehbm9Ak4vwqL4bi1pXR6cjzfA/XFaV5yZI1D63rkuCFUeGJXZD4jr3y8iDVzdHTGV3eSJ1gDpd1JYsBL5eah2EvEOayqWZ1nga2i+V+xEP3Bcc0vj/GeanglI+"
`endif