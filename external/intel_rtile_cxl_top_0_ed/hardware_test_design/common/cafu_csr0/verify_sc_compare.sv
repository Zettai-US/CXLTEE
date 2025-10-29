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

/*  Page 602 of CXL 2.0 Spec
*/

module verify_sc_compare
(
    input [511:0]   received_in,
    input [511:0]   expected_in,
    input [63:0]    byte_mask_reg_in,
    
    output logic [63:0]  compare_out
);
   
logic [511:0]  compare_z;


generate
genvar i;
    for( i = 0; i<512; i=i+1 )
    begin : gen_compare_z
        assign compare_z[i] = ( received_in[i] ^ expected_in[i] );
    end
endgenerate

generate
genvar j;
    /*
     *  do an binary OR of each byte to see if it has a mismatch but then
     *  AND that result with the byte mask index of that byte to see if 
     *  it is a byte that is enabled
     */
    for( j=0; j<512; j=j+8 )
    begin : gen_compare_out
       assign compare_out[j/8] = |compare_z[(j+7):j] & byte_mask_reg_in[j/8];
    end
endgenerate
    

endmodule

`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "Y6zO+dQwqbqwMTPzkwKex5Z1lCFU1TSE9TgOkP6eUb8KHDhXBNcG1v3W+VwFwW0KsoQl+fBl4NrwuSHZkXrvZoT2+xvwt9Cl6v9Uo8VMXiOr5jyJU8IzVtr9A/OZEM6ZQserbDjO1tH+GkB7GCwB4PDczaWyBpByiJNMJTwbfZ0yLQ0v8q7WRGEBvIidYP29Lyz6NjAQ4sffmUXjA6lAQ0nOueJWtFSveMGI0rSj8lZNqQqNuZDcuvYv67knE+AwSVUt1e0yusdvr5f46DW7i8AYntzcKKiTi93eJZ+MMIXeBLtZLJWBxPnfC407gj8bi0RfdYkDSZyp0v51BDImcc7y0b3z6VAw3xQhTlDcCbu6a9yGsYiAzexaQJ9Lpg0k9k17qy455sVtByMfcn/pBhVXiU2/IVj5QKi4TJq1uZySFX8gfv9u6t2FtGLW9El4MB7eoPNcKeyQ29nhikWi7ps4JmQfIAl4irIOLpVKeAPlA4hLiGXSzvIqqt0hooTyynIGCSS5TYFQqGzcVhfWSc+c5wzyhWztm9uVERzn4t36/XvG4aJ5TLEmgnWWXXDqAAOz0O7PCr85F9WaQr0Xk310hQUh2agIk55WjkVOwpV2aLUJrwvk822YaXZdsDZfhRxbPU0CK+THm6nwsqvTdhi1aGxzIe7WHfrZ5WJCHzjneiqRFEHqYcQjOaDTG8eXty5mBYCI/sOhhLI1QdWuUhrR112LCL9WnUBZGHfIHK3Bi2zSq+7WilMlhHeHd1sRVlbaAnzMPQUEGWf0LI3qv2pRH5xsEZV0jxyEJP+bMbxfji+2IORQlOiCxatnw4TIfvlBQ8O3aUZzr8nM3JTqDQFcVXiTmu0l5xR1r7Si05tLIqIcd2ur5ZtJ2LKO+t966VhPZRFsDyssK7Gws0KgTuxJB2nR+6cpW0yKXCuiQu4wouwHBagFhAUrnZACxkfPuSnl7PwY47KyYuVPo98dFsQFViLK5Ww4ce2LxpT/FUMROLNGs/I7+TFdBm4BOCU8"
`endif