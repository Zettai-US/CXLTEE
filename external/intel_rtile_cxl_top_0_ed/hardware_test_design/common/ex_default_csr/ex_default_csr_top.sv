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

module ex_default_csr_top (
    input  logic        csr_avmm_clk,
    input  logic        csr_avmm_rstn,  
    output logic        csr_avmm_waitrequest,  
    output logic [63:0] csr_avmm_readdata,
    output logic        csr_avmm_readdatavalid,
    input  logic [63:0] csr_avmm_writedata,
    input  logic        csr_avmm_poison,
    input  logic [21:0] csr_avmm_address,
    input  logic        csr_avmm_write,
    input  logic        csr_avmm_read, 
    input  logic [7:0]  csr_avmm_byteenable
);

//CSR block

   ex_default_csr_avmm_slave ex_default_csr_avmm_slave_inst(
       .clk          (csr_avmm_clk),
       .reset_n      (csr_avmm_rstn),
       .writedata    (csr_avmm_writedata),
       .read         (csr_avmm_read),
       .write        (csr_avmm_write),
       .poison       (csr_avmm_poison),
       .byteenable   (csr_avmm_byteenable),
       .readdata     (csr_avmm_readdata),
       .readdatavalid(csr_avmm_readdatavalid),
       .address      ({10'h0,csr_avmm_address}),
       .waitrequest  (csr_avmm_waitrequest)
   );

//USER LOGIC Implementation 
//
//


endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "swxC1cyBeM4mGlu/VUqBotiiOh8vVrW+2i0o+JyeZngTDWeWFUU0zpH1ZnXXqxZOPMozjYgJssVVSbEnRKrPZfDV8p+kFMdv3bzUIHvg52FXyczeOKEWkU0DTXynE36voF57lALaZI91uF1sgjq+2Loh9eTeUB22ep31OELbYMZK3Rk5QqgMYZY74zMRYeImZXKZuOJNHrbPHMl9T189w3KAuPybtvYyTZbeGIy/zU+c4LjmDIztTlyPevBfOa2ZHZHGeeOPd4w/15ys+Q+orJrEPJzxQH0BHbJ6LPVxc84r0+BmRpX57AfbZ8v7V1YFfaY+EGCtwGKrWvkY8gMUsBvUveAG1bng4U5sldKMj8cgopBWCc/opCdwZXgbS++zvxe3yUOcia58MhM9h8mvguTzlZBG7LVmh/c/cqvjQHHfVDlfTA5pX8IBoFtQL9tT9i6aMIA36n49qImUHDoc5m5YMQfpjfZ5vXCJNAmkyRLXvYv67r/TigQcP0YVmSChqiz/9sGgMoTx88+tYHkGdIF5ZcD4N0E1bXb97Je+70Exy9vJJOrmncxSpAj2+0cnlhcnBzl2/VgL+XsdnSH5gPddGfLC5StrBvhz9/yxYJiRWxJB7rNexQ93IQstzvEiZI/rs24RHJS15BTsunC8bxOHui0GtRza98dCa8z0/bz+77peH8C8BaNzpjGJxY1Dy4Eg1Phjc+i+kbgUiiMvMlBh9xJds6GrpkEjL3GyKk3aaOnlS7ghdIcAWKEjUCCM34pZ7KCy7B3ZZBKNKxO6pZDsl8ktueY7LvzPy+ERCsVfQT5RPYd8N12kCfcnfJuPMc0uItGBSThXEC3Q4VN3Olhr/+/w7hzjYDkmUMOgfsYFrEqhKES+P4XKh4FzibdhIT0i04lWV0RG8UQiov9r5WvJBvvkdURCvkGzj6ph+EvLEvvGvYOH3DQ7g/jkXcZTNVpuJtCHQR70qxs6CcsRg3VbP10hCCbp5CHrAU35pguPiCiKbUJytDcreUAMgZAZ"
`endif