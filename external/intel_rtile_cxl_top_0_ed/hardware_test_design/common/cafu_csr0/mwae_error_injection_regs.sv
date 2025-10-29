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
`include "ccv_afu_globals.vh.iv"

module mwae_error_injection_regs
    import ccv_afu_pkg::*;
//   import ccv_afu_cfg_pkg::*;
   import tmp_cafu_csr0_cfg_pkg::*;
(
  input clk,
  input reset_n,

  `ifdef INCLUDE_POISON_INJECTION
         input [2:0] algorithm_reg,
         input       force_disable_afu,
         input       i_cache_poison_inject_busy,
  `endif

  output tmp_cafu_csr0_cfg_pkg::tmp_new_DEVICE_ERROR_INJECTION_t   new_device_error_injection_reg
);

logic cache_poison_busy;

`ifdef INCLUDE_POISON_INJECTION
  always_ff @( posedge clk )
  begin
         if( reset_n == 1'b0 )           cache_poison_busy <= 1'b0;
//    else if( algorithm_reg == 'd0 )      cache_poison_busy <= 1'b0;
    else if( force_disable_afu == 1'b1 ) cache_poison_busy <= 1'b0;
    else                                 cache_poison_busy <= i_cache_poison_inject_busy;
  end
`else
      assign cache_poison_busy = 1'b0;
`endif

assign new_device_error_injection_reg.CachePoisonInjectionBusy = cache_poison_busy;
//assign new_device_error_injection_reg.MemPoisonInjectionBusy   = 1'b0;
//assign new_device_error_injection_reg.IOPoisonInjectionBusy    = 1'b0;
//assign new_device_error_injection_reg.CacheMemCRCInjectionBusy = 1'b0;

endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "g5/7VY7gjafKVXE3awRDT/zv+QCaNd2c5JJEP7vaAZPhdgilbvs96w/N6lQnzrsWh7Qnn7bI8PxEv1Vo3YmQKIVeBVMJ90StaLVoq7u7YauYrESeokzc97BKf2LVC21hO5NX3WPi5MYYbRcLzcb1cSX+B81yMOcd6pFih2NiLk4CFhOyd2WbbMEc4+PCx3UIKzAzQ90wwUajaaWN9YWaQJq1CYPcX9edSp8c0X8cWp357XX0fJIPw9jTvacWeYOTxSfEBWvBV3/dw/GQRVRIYaQjve9w5IOwmOIQN/WuYTLn58VJmIEca0QA+6L4CZCZ/YMbOyCmxLcJoCrk/rkfsMYxeD6SBOxypZrraO+N3QrZInAN6wV6qnt+Qz6tCHtoXxqCXwyGKx/i6hpqXzzFYrTgs5MLPyqPMFDQlqyKXtgc2p3dEGIU4BsuWLKiNB5rL/UAkDgDgiu4tXvmVjnINl/P9GhuN3g7IsSP/Hy+7z2llKp8Ujw9tTj4hRJr8JnkUTKAReYhPZ2RqnfgZrgJEvx6wFnF4wq89wuwQ0SUliOjYA6qa0pUkCMRc5NVujQG6lGjE+bqTwAVrcSCeLdY721QYsLCasc9RacJTqzJg8T3YZndcigtEmraxvmosrK//2TFStyWIrTkCkH1QBQ3Wi7/qDaYocLRQGFFWkamAhDarIlD2xHGKElccjFW2mdffhpu30iQAiqnjMJInd1zyNZbJBnVsA/dDEXQk2PRVwOwy4GeHRN1+temqrO25qI+Oe/OuKqLkT+DOrYODG0LvjcXF3WDIk2/uUTpEsQK/kitv350DVPQORb7m4kAgDd6Wo3lAYbqNlZNoaVmJEVHBft9cWlNuhkkhzU1gJQ/Lkj8UoxGJxJ5u+fZuxdWJO+/jwJisTO1BKachMeM4oN55GL5a325zIQ4e9kdDagwBGquELToX80ItjgMdJfIYO6fQFo+Lpjxpe+qDKqp5fCfDwFF+gA/JDzpGtqbN5w9wELMFdxc8Z1VcdXXcTkAOKHJ"
`endif