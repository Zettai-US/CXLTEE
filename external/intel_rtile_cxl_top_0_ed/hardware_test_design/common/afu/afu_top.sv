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




module afu_top

import ed_cxlip_top_pkg::*;
import ed_mc_axi_if_pkg::*;
(
    
      input  logic                                             afu_clk,
      input  logic                                             afu_rstn,
     // April 2023 - Supporting out of order responses with AXI4
      input  ed_mc_axi_if_pkg::t_to_mc_axi4    [MC_CHANNEL-1:0] cxlip2iafu_to_mc_axi4,
      output ed_mc_axi_if_pkg::t_to_mc_axi4    [MC_CHANNEL-1:0] iafu2mc_to_mc_axi4 ,
      input  ed_mc_axi_if_pkg::t_from_mc_axi4  [MC_CHANNEL-1:0] mc2iafu_from_mc_axi4,
      output ed_mc_axi_if_pkg::t_from_mc_axi4  [MC_CHANNEL-1:0] iafu2cxlip_from_mc_axi4
    
);




//Passthrough User can implement the AFU logic here 
      assign iafu2mc_to_mc_axi4      = cxlip2iafu_to_mc_axi4;
      assign iafu2cxlip_from_mc_axi4 = mc2iafu_from_mc_axi4;



endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "/VXyQUx++dbdtCs/nuE07Mp8M9Xqsb9R6HGCqfywzAotZHPJMKM8vRb5R+4sHFDJb5sYovyy4kKT/q0iT1sDzjJFtOZCp3cWwYEuBDWn2rvVrKj81UCDzZTWmbCzEdPghkXShZInPyq+kH3NrkrjuDdH4PaR9f8YeBeUzx1nbqLujPWnZnnaSfjmjcme6bSup+TzBjjouOUnrJqYx3WDkMUVktY+ruUuzPHiEEhBW0XFMKXPqnUsuyLHhiZbw1GhxZ6+uohVTeOm+PkUnIzWze6ZeLgjzZlWjTX+aF3wgwamZAe0hopyFIxPQ2zUsG+HCTgNymP8Cr6umyYQnezb37rgGrqxlID036y0Sg9KS8W36xCq+xTpwZa+1xOcL0BGxbpTnsaXARyl0ElSAOvvKG3sb3as2prh0n3ZhZlWQ0PRtHKFWuaKSYGC6QDfhxNBf/OOyUplnDK4lNjFUi31mrOQ6ZwiV67OmXvv/pJLPF/V7qhT2tkcMbTVfn3gC7dprOUetUmGcWKRXMtY/NKVqL7svakPaoc3odp3mmo4Q5oYyWbY9OptKP73JfenmvuMZI2MF84hVFmsiS90FsM1va6tzFPr5WfrxO5bWmb1R0OBIPI3onOQ5DAsqbjCKBZmJg0eXg5GFBDyPs7k4fj8k+mnRt3ooIyPDlxJcJ9lDUbS7c93YTqY7wxwi8xpMfUPgch5DglXG+BX2XFc3bLdGjWWArr4EXCYCVV9V8RBb4fKKK/U23intZp6zEXjqvs5w+IrhQOLhL5wUQVtAabwndnZxGPq6Xg3w/+KMkghpyx6S9QZakERXNYUUSH93cxaPUithdhQvv5ak60Jxj053+FqmHOScuJUkqxOtBEaY7sNmkNggu36m/YwrTX033XYXYwbqKefPvkYo3A1kwoLhfUCU0htShlb9qJLjgDZJw7Yz97CnLVkNXbC3fIaSn0+rn/a+ppdwfzczet7dx30UNx5QGjtHOqE4Qf+0SSm91CaguVn7mz6+EyXjVB1nDCe"
`endif