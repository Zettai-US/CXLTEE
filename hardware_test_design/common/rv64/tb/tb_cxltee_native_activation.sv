`timescale 1ns/1ps
module tb_cxltee_native_activation;
    tb_cxltee_security_boundary #(.NATIVE_KEY_PROFILE(1'b1)) test_native();
endmodule
