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


//------------------------------------------------------------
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
//------------------------------------------------------------

import cafu_common_pkg::*;
module intel_cxl_afu_cache_io_demux( 

    input					clk,
    input					rst,

    input					afu_cache_io_select, //afu_cache_io_select == 1 ? select io else cache
    //--to/from afu
    input   t_cafu_axi4_rd_addr_ch                   afu_axi_ar,
    output  t_cafu_axi4_rd_addr_ready                afu_axi_arready,    
    output  t_cafu_axi4_rd_resp_ch                   afu_axi_r,
    input   t_cafu_axi4_rd_resp_ready                afu_axi_rready, 
   
    input   t_cafu_axi4_wr_addr_ch                   afu_axi_aw,
    output  t_cafu_axi4_wr_addr_ready                afu_axi_awready,   
    input   t_cafu_axi4_wr_data_ch                   afu_axi_w,
    output  t_cafu_axi4_wr_data_ready                afu_axi_wready,    
    output  t_cafu_axi4_wr_resp_ch                   afu_axi_b,
    input   t_cafu_axi4_wr_resp_ready                afu_axi_bready,    

    //-- to/from cache
    output   t_cafu_axi4_rd_addr_ch                   afu_cache_axi_ar,
    input    t_cafu_axi4_rd_addr_ready                afu_cache_axi_arready,    
    input    t_cafu_axi4_rd_resp_ch                   afu_cache_axi_r,
    output   t_cafu_axi4_rd_resp_ready                afu_cache_axi_rready, 
   
    output   t_cafu_axi4_wr_addr_ch                   afu_cache_axi_aw,
    input    t_cafu_axi4_wr_addr_ready                afu_cache_axi_awready,   
    output   t_cafu_axi4_wr_data_ch                   afu_cache_axi_w,
    input    t_cafu_axi4_wr_data_ready                afu_cache_axi_wready,    
    input    t_cafu_axi4_wr_resp_ch                   afu_cache_axi_b,
    output   t_cafu_axi4_wr_resp_ready                afu_cache_axi_bready,    

    //-- to/from io
    output   t_cafu_axi4_rd_addr_ch                   afu_io_axi_ar,
    input    t_cafu_axi4_rd_addr_ready                afu_io_axi_arready,    
    input    t_cafu_axi4_rd_resp_ch                   afu_io_axi_r,
    output   t_cafu_axi4_rd_resp_ready                afu_io_axi_rready, 
   
    output   t_cafu_axi4_wr_addr_ch                   afu_io_axi_aw,
    input    t_cafu_axi4_wr_addr_ready                afu_io_axi_awready,   
    output   t_cafu_axi4_wr_data_ch                   afu_io_axi_w,
    input    t_cafu_axi4_wr_data_ready                afu_io_axi_wready,    
    input    t_cafu_axi4_wr_resp_ch                   afu_io_axi_b,
    output   t_cafu_axi4_wr_resp_ready                afu_io_axi_bready

);

    assign afu_io_axi_ar         = afu_cache_io_select ? afu_axi_ar             : 'h0  ;
    assign afu_io_axi_rready     = afu_cache_io_select ? afu_axi_rready         : 'h0  ;
    assign afu_io_axi_aw         = afu_cache_io_select ? afu_axi_aw             : 'h0  ;
    assign afu_io_axi_w          = afu_cache_io_select ? afu_axi_w              : 'h0  ;
    assign afu_io_axi_bready     = afu_cache_io_select ? afu_axi_bready         : 'h0  ;

    assign afu_axi_arready       = afu_cache_io_select ? afu_io_axi_arready     :  afu_cache_axi_arready  ;
    assign afu_axi_r             = afu_cache_io_select ? afu_io_axi_r           :  afu_cache_axi_r        ;
    assign afu_axi_awready       = afu_cache_io_select ? afu_io_axi_awready     :  afu_cache_axi_awready  ;
    assign afu_axi_wready        = afu_cache_io_select ? afu_io_axi_wready      :  afu_cache_axi_wready   ;
    assign afu_axi_b             = afu_cache_io_select ? afu_io_axi_b           :  afu_cache_axi_b        ;

    assign afu_cache_axi_ar      = afu_cache_io_select ? 'h0 : afu_axi_ar       ;
    assign afu_cache_axi_rready  = afu_cache_io_select ? 'h0 : afu_axi_rready   ;
    assign afu_cache_axi_aw      = afu_cache_io_select ? 'h0 : afu_axi_aw       ;
    assign afu_cache_axi_w       = afu_cache_io_select ? 'h0 : afu_axi_w        ;
    assign afu_cache_axi_bready  = afu_cache_io_select ? 'h0 : afu_axi_bready   ;

endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "/VXyQUx++dbdtCs/nuE07Mp8M9Xqsb9R6HGCqfywzAotZHPJMKM8vRb5R+4sHFDJb5sYovyy4kKT/q0iT1sDzjJFtOZCp3cWwYEuBDWn2rvVrKj81UCDzZTWmbCzEdPghkXShZInPyq+kH3NrkrjuDdH4PaR9f8YeBeUzx1nbqLujPWnZnnaSfjmjcme6bSup+TzBjjouOUnrJqYx3WDkMUVktY+ruUuzPHiEEhBW0UskN0gCnZ/7FWMiDxvY6xy4/ugrA9c2kYsH0gwmP9+uKp/HVrRyr9KO+zziaYc3si152tdmgRcL5GR6AsZLXhsPX1uosRmrO+zDf16g+7nVt9TaLJig3LWArw03x0R2pgYwTbATTX2MqlBdlWBtg6BK2fK+E2a862YyJNqpd7q/xTYTHDV1pHjsZVFxRlJmir8onp3DlzBWsxJ28mx2suafzAYFhyllfkbVdmoOw/DUDXyx4/vtUqnAVizStxZjCwl4VBTjx5RWZG0gBMPUfuXWh3jPhye3f9tnQ047Y978q3iH0caF5UNnacL5WR/IEQr9q0p0Izqdt0vIRQsQ92gy+zZrEi5cuRPQaf5Mfu2O/t96B+j5nMqD2OUlolWTrH+ii2x/wqX8OvG1JDscxC5f/+2wQA2mEmofWP4d3ClkEN8AQ8sC6diCcWMQ8KlhA+rUQQL9c7Ks0bz8Dj3RfvqmFi9UiKrKB8Pos1Gt0srU5Omz8RQl3h0huX1Jjdd+VO9kW3X6SnnArrcMy9+1kYO9/M+wBZdcAqL6OQnPqAD0Y5FW6XW88ATdzR47XlZ31LGPOkJAO+H3MJ3oGHDqA3O+NDeDtGygk1Vgppw9MLU8swYFlGQtPgZTqbsMDLO8frcu3DBzGncuYMHXbT3SH3UztCLcYGLC2hMlt1SALVVNtl+vGxde9ttrI6GFVX9HxOQ16228l12eBZqAY5gHuG16WrN8+KxwzLuI5RJ09bI2LRonWcyAVNGz4FD4pLVL3ks4ACW5FwZKSlIMttrgSpN"
`endif