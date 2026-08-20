`timescale 1ns/1ps

module dcfifo #(
    parameter intended_device_family = "",
    parameter int lpm_numwords = 32,
    parameter lpm_showahead = "ON",
    parameter lpm_type = "dcfifo",
    parameter int lpm_width = 64,
    parameter int lpm_widthu = 5,
    parameter overflow_checking = "ON",
    parameter int rdsync_delaypipe = 3,
    parameter underflow_checking = "ON",
    parameter use_eab = "ON",
    parameter int wrsync_delaypipe = 3,
    parameter read_aclr_synch = "ON",
    parameter write_aclr_synch = "ON"
) (
    input  logic                  wrclk,
    input  logic                  wrreq,
    input  logic [lpm_width-1:0]  data,
    output logic                  wrfull,
    output logic [lpm_widthu-1:0] wrusedw,
    input  logic                  aclr,
    input  logic                  rdclk,
    input  logic                  rdreq,
    output logic [lpm_width-1:0]  q,
    output logic                  rdempty,
    output logic [lpm_widthu-1:0] rdusedw,
    output logic [1:0]            eccstatus
);
    assign wrfull = 1'b0;
    assign wrusedw = '0;
    assign q = data;
    assign rdempty = 1'b1;
    assign rdusedw = '0;
    assign eccstatus = 2'b00;

    wire unused = ^{wrclk, wrreq, aclr, rdclk, rdreq};
endmodule

module scfifo #(
    parameter intended_device_family = "",
    parameter int lpm_numwords = 32,
    parameter lpm_showahead = "ON",
    parameter lpm_type = "scfifo",
    parameter int lpm_width = 64,
    parameter int lpm_widthu = 5,
    parameter overflow_checking = "ON",
    parameter underflow_checking = "ON",
    parameter use_eab = "ON"
) (
    input  logic                  clock,
    input  logic                  aclr,
    input  logic                  sclr,
    input  logic                  wrreq,
    input  logic [lpm_width-1:0]  data,
    output logic                  full,
    output logic [lpm_widthu-1:0] usedw,
    input  logic                  rdreq,
    output logic [lpm_width-1:0]  q,
    output logic                  empty,
    output logic [1:0]            eccstatus,
    output logic                  almost_full,
    output logic                  almost_empty
);
    assign full = 1'b0;
    assign usedw = '0;
    assign q = data;
    assign empty = 1'b1;
    assign eccstatus = 2'b00;
    assign almost_full = 1'b0;
    assign almost_empty = 1'b1;

    wire unused = ^{clock, aclr, sclr, wrreq, rdreq};
endmodule
