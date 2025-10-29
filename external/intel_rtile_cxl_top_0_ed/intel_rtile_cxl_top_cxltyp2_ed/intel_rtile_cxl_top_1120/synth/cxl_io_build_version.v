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

module cxl_io_build_version (data_out);
    output [31:0] data_out;
    assign data_out[31] = 1'h1; //1 - debug, 0 - release
    assign data_out[30:0] = 30'h00000000;
endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "rKYh+ydJZCTi9alFOXDvejaHo8DUGFhzb+bVqr7w9PV+z8oxyBY3JDIyEB5i0tOkWi6gWZrI/LPRksHnvNufWwmIVA+gYiUn3X2tmsUruIw5zDIDNJVObHvr+aEkkc7Z+Du3w1RT8vub8m7AwXrxVT8zWQO6QJmnJBJ8KrTySJRhp5XZF3lXkn02tjj0ToXrxWWIjPRZu3S+jbXckEX244+m33UHDtesI9ArM1TrYg+FRmO9RIhN5yEyTZMReFJQnSxWUvUUvfrbw7nljk4KUC2WRnNWNxj4VC+2HcC+ZZftCzXyP97lAToECM0k76j0YTaoPyHCFpwCJt/9WmkMh/ORaqyeiILrZ03vYu8oFCXRKAbUtZII3onppMGVsNk15eiW9hhMjUOxPSA0il8wcGPZwPFJWK/jhwr0dyPN1JfVOgBaTBdVTPu+jOl82LLZR51rvVXu8RKZSP4kWvrn6EQY9/PUkTyWkPpQAvzQJLPkp1kj9Zd+fgQBOAPdPm8qtDshiBAicuI/8GXPbUwlp1OAsxKS6b/d3TwmKYqYPFcBhaAtNNonorqR9CgV/r+bft2iFrxkl+CI1B73Iqb/+zcKjOF18cSX+yfxzpEyzyxF2TL0SFAOMs1GAsQ0oIojC9/f8jTxp0xZrCcgzG0fkmwLozNRZW2NObMvH6yAEoOpNgtvPZIr1++z38Nl7utnkCtffGRdT0Aq/U7M8WfvFQyOpK+bxYPV8PayhFA9/BLDgKs1126KGSwaY/e0n/23bR9ZP1Qw2yE4YnsMHyp/Bj6L/naQbQ243LsIKwZEKT7e0GtvYENlRmt1loiC7aL44S283YoCiqYXWIAEU8T8CXp02gt1e0os3SepSf6nWYoK3GBgoZ+EH3RhQpzAvNh46AGTgfJB77wjA+ugzC4aL3hKF6i8DGZmZgrhNKnuKsQm2bkmUQUZL3B4GkF/MzFfWRYwfV5F9Jr7l9Twm6PKid199uviCCzT+ucGIruJXa2v9/NDDtUG99whiPPpM/c1"
`endif