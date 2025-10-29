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

module cxl_io_image_version (data_out);
    output [31:0] data_out;
    assign data_out[15:0] = 16'h4093; //CXL IO version
    assign data_out[31:16] = 16'h5310;
endmodule
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "rKYh+ydJZCTi9alFOXDvejaHo8DUGFhzb+bVqr7w9PV+z8oxyBY3JDIyEB5i0tOkWi6gWZrI/LPRksHnvNufWwmIVA+gYiUn3X2tmsUruIw5zDIDNJVObHvr+aEkkc7Z+Du3w1RT8vub8m7AwXrxVT8zWQO6QJmnJBJ8KrTySJRhp5XZF3lXkn02tjj0ToXrxWWIjPRZu3S+jbXckEX244+m33UHDtesI9ArM1TrYg/9xgAp6/1FyWTyt9tteaOcpPi8xqSkGA70KeBNnNS0ayw1UEnL0IEBu0SMi+/fT/qQa9Bt4rI37fzAW8CGrjKwG/M/2FO2qCx2SYv5F1v/FSNPPPYXdJ6QH8FDwmweUUtG0mpjBiAZLy4gUgACbGUqhCsKvZk4IdvdYrzw8jEz7XF9YYm+p4oTNhucBeQx/pRrwrQIt455EmHs3+qGJq4TxFtk3ffs4qGJmKlfu0PYHQoxXcrpQoXwlQltNkvMpEEm4Q9TPypvZJv3YAec1jXYnO3Fc4G+/rQqjnzMHsJl/ldNzRyJ8BLcsn104HoiFEUK/BoljYJuLPx9gyu06Jk+HHD7Wezpf+RD/bLUrpbhtkr6jrBiTzmapNGMb3G8twjbOw/FHsEFxQa4D7sED9YrgMf3M6hOzzS1wculvQCVjmhdZ4dPCScWHVrjB4ttwgzg/9tFU2GFJB61G9/7ocj4LA5l/3DhGN5BJOyfRo7VAe13Ob6TFt4qon/gYh9Xemq2FGm3BZJXSciYp3FK2avksTx6kDfh7RWdzmpMOWjZjkeCCIiupHFHJS/AtVhixl2xGs+ywhxD3IHcMyiUkgtVJKyoTw62cH5DLX+kzzKB8Ylcz2WlJ35/Q2gPPsJ/sLKWRjLDie6cN/+j9plpMAwwAVcv8O/sCXAutmQEwoFtMM2mVV2ojMbsH8VSayePM18u/FDvA/6ryVU2PtmZuDR1C5St6+AV/Wvq9YlV25GVF45qigrgAGZzibDIo+LBe4wToP+nLaJWVF1lLEMMYOi/"
`endif
