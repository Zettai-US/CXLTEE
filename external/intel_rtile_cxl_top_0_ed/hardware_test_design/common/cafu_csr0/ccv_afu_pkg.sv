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


// Copyright 2024 Intel Corporation.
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
/*
  Description   : FPGA CXL Compliance Engine Initiator AFU
                  Speaks to the AXI-to-CCIP+ translator.
                  This afu is the initiatior
                  The axi-to-ccip+ is the responder
*/

`ifndef CCV_AFU_PKG_VH
`define CCV_AFU_PKG_VH

package ccv_afu_pkg;

//-------------------------
//------ Parameters
//-------------------------
localparam CCV_AFU_DATA_WIDTH   =   512;
localparam CCV_AFU_ADDR_WIDTH   =   52;


typedef struct packed {
  logic illegal_base_address;
  logic illegal_protocol_value;
  logic illegal_write_semantics_value;
  logic illegal_read_semantics_execute_value;
  logic illegal_read_semantics_verify_value;
  logic illegal_pattern_size_value;
} config_check_t;


//-------------------------
//------ Parameters for Alg7
//-------------------------
typedef struct packed {
  logic [8:0]   axi_id;
  logic [51:0]  real_address;
  logic [511:0] extended_real_pattern;
} alg7_fifo_data_t;

localparam ALG7_FIFO_DATA_BW = $bits(alg7_fifo_data_t);
localparam ALG7_FIFO_DEPTH = 16;
localparam ALG7_FIFO_PTR_BW = $clog2(ALG7_FIFO_DEPTH);








endpackage: ccv_afu_pkg

`endif  // `define CCV_AFU_PKG_VH
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "g5/7VY7gjafKVXE3awRDT/zv+QCaNd2c5JJEP7vaAZPhdgilbvs96w/N6lQnzrsWh7Qnn7bI8PxEv1Vo3YmQKIVeBVMJ90StaLVoq7u7YauYrESeokzc97BKf2LVC21hO5NX3WPi5MYYbRcLzcb1cSX+B81yMOcd6pFih2NiLk4CFhOyd2WbbMEc4+PCx3UIKzAzQ90wwUajaaWN9YWaQJq1CYPcX9edSp8c0X8cWp1vq/7G87Nc5AB8tjIDFxG3X2Dnk91EzvXtTrLKnsVyDeblyxfDx3OafKX5Q0OfktuXox4peSb7fRU1ivI7K0tEba4llJ+YbbmflYYVnHzi4RibXc6aJDpaRrJP26oZ/2CK06VAkUayP2p6FJbE8WyaMSYSvTbT88Oc5iX02+F+u8UnVRJExu3TEAkKiArpdkCGc6lX0KOB3dCtr9kWPLnyE1t4jw0sAon6SW+n0ecVaUPDG3JAA7xEBJqlCx3cvvY/u4+Wli2ZI27YXbVDsGSXYq6XhCi8yMgcGsk54i3AsfsF+Crb/bqeODp+eO6Ar1USVYwrz71ONYg2AeL6hR7Ev8xbGaJd+r5dKRCvnQEJE1uTWbOPbcCOpktM78I/f4sqoi+p+iSASYid6PO1+P8Frzlt4H9nDhY12MIOzvqUcDIiRyDJjt+3MA4JmSzyxJ6QY2IwKXIpUulWPS5Evirgss1bDF5Mcfed/eguwDYo8wZ7++fcOWIqw9rbRATqf+5fZ4Qt83RgIovvzMoBSDDNYkSI0WGlaRvSdPTwZLZHHuiraGzL1+azLCUipYBoilWQP2urzUgaLNz99U/MImv616ZdK6jJ9xvt1Nni6nZspuMGXQtTu0QKW9Qg5xiir7S5qNE9iv/FYmWbobWSlPo/VljFGVa74mezuVWnGXmTlUJgpsPalKGGrurWnUILc+KmQn+yzb8J5v2UjrhR4FFn2e9IYr3AZCzIAz2l0RnMPNR5XhwLFWt5FRmu8OW1ZpOszyncWmhAiil/nnJDNTOA"
`endif