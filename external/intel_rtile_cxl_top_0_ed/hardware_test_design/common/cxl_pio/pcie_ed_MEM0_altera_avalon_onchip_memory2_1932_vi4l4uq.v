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


//Legal Notice: (C)2023 Altera Corporation. All rights reserved.  Your
//use of Altera Corporation's design tools, logic functions and other
//software and tools, and its AMPP partner logic functions, and any
//output files any of the foregoing (including device programming or
//simulation files), and any associated documentation or information are
//expressly subject to the terms and conditions of the Altera Program
//License Subscription Agreement or other applicable license agreement,
//including, without limitation, that your use is for the sole purpose
//of programming logic devices manufactured by Altera and sold by Altera
//or its authorized distributors.  Please refer to the applicable
//agreement for further details.

// synthesis translate_off
`timescale 1ns / 1ps
// synthesis translate_on

// turn off superfluous verilog processor warnings 
// altera message_level Level1 
// altera message_off 10034 10035 10036 10037 10230 10240 10030 13469 16735 16788 

module pcie_ed_MEM0_altera_avalon_onchip_memory2_1932_vi4l4uq (
                                                                // inputs:
                                                                 address,
                                                                 byteenable,
                                                                 chipselect,
                                                                 clk,
                                                                 clken,
                                                                 freeze,
                                                                 reset,
                                                                 reset_req,
                                                                 write,
                                                                 writedata,

                                                                // outputs:
                                                                 readdata
                                                              )
;

//  parameter INIT_FILE = "pcie_ed_MEM0_MEM0.hex";


  output  [1023: 0] readdata;
  input   [  7: 0] address;
  input   [127: 0] byteenable;
  input            chipselect;
  input            clk;
  input            clken;
  input            freeze;
  input            reset;
  input            reset_req;
  input            write;
  input   [1023: 0] writedata;


wire             clocken0;
wire             freeze_dummy_signal;
reg     [1023: 0] readdata;
wire    [1023: 0] readdata_ram;
wire             reset_dummy_signal;
wire             wren;
  assign reset_dummy_signal = reset;
  assign freeze_dummy_signal = freeze;
  always @(posedge clk)
    begin
      if (clken)
          readdata <= readdata_ram;
    end


  assign wren = chipselect & write;
  assign clocken0 = clken & ~reset_req;
  altsyncram the_altsyncram
    (
      .address_a (address),
      .byteena_a (byteenable),
      .clock0 (clk),
      .clocken0 (clocken0),
      .data_a (writedata),
      .q_a (readdata_ram),
      .wren_a (wren)
    );

  defparam the_altsyncram.byte_size = 8,
//           the_altsyncram.init_file = INIT_FILE,
           the_altsyncram.lpm_type = "altsyncram",
           the_altsyncram.maximum_depth = 256,
           the_altsyncram.numwords_a = 256,
           the_altsyncram.operation_mode = "SINGLE_PORT",
           the_altsyncram.outdata_reg_a = "UNREGISTERED",
           the_altsyncram.ram_block_type = "AUTO",
           the_altsyncram.read_during_write_mode_mixed_ports = "DONT_CARE",
           the_altsyncram.read_during_write_mode_port_a = "DONT_CARE",
           the_altsyncram.width_a = 1024,
           the_altsyncram.width_byteena_a = 128,
           the_altsyncram.widthad_a = 8;

  //s1, which is an e_avalon_slave
  //s2, which is an e_avalon_slave

endmodule

`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "swxC1cyBeM4mGlu/VUqBotiiOh8vVrW+2i0o+JyeZngTDWeWFUU0zpH1ZnXXqxZOPMozjYgJssVVSbEnRKrPZfDV8p+kFMdv3bzUIHvg52FXyczeOKEWkU0DTXynE36voF57lALaZI91uF1sgjq+2Loh9eTeUB22ep31OELbYMZK3Rk5QqgMYZY74zMRYeImZXKZuOJNHrbPHMl9T189w3KAuPybtvYyTZbeGIy/zU+4j0pICf5T+g7byDcHBOLeyPD69/coUDW+/Cs9LPV5Z3tXv8tfhRQZgs62HsDRaic0YBkWWvOdogX2mtk8DwXNePrLurHqXGuyVFkiTcCdjtswwciuF8o5T9e6fFWaj1fn1ff8yT6E22ro1R3OLggRrc1SxMYTCVpLBUYwqbvK9GaVspOFH4hkFLfar5ZjOFTaW5LFSinkCsT+Dm5hQqbP924YKy3EerWZx0QtQWTeuIL5zjl1tINF6oL8oLNtqwh+1tpntFVU0vYUW+NZO+HhY0PdPOQIqTn68vDi0Wwd4Q5IWFfHRtAEnHnoUHSW2EgeTfDx4pn1n+z5a3gt3ud8qBtlNA3+g4f4598yiiqs6+Kxv5CMyymDbqOUdoGqLKO2ANGBRI4PU/o5/45AR1q1YveHNJakoOt6PvA47KeNEaVdmTeAI2KrqseCk+A3CXQKfUL7Sc+2GejVjmYWE32VwkaVJJYjgIehVcNgXjAlEuUTgytUvWSYpts5ouqXNqlyIi3RPclyNN9cQf6eyQKIbKZZF1yglBAdMRFD0V8B7FVYmspdWU9KqZcfv4V2866Lcle/heI9EVZ1SG7L72fC37dKYC34k0WhJ7Yro+ennh4pbYuSosMMdS/SKzci74Io8Z3DPT5i1aty6QCA4AxBK+Z2BXyjPoDN1pD3pzHcH4p7Kiky1kxFEIeYmcA5XlAZvO9vcc2utzvZpvrZsDfOpqkhEM9lw7/oONJ9dyM7L5XpQUoNoBUHOHic/UgOJt8OsVlDUYEvybOf2bzGI5w0"
`endif