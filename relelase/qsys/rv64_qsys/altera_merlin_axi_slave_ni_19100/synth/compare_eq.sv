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


`timescale 1ps/1ps

module compare_eq #(
    parameter WIDTH=10
) (
    input [WIDTH-1:0]  in_a,
    input [WIDTH-1:0]  in_b,
    output             equal
);

assign equal = (in_a==in_b);

endmodule 
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "VDv2IgOtJR/SzaNQHg+9Aj8qwqlbyn1iYmKkvNucn5FHJMjMkfS3AgH3z2i0/HkOyMwM+z5BL/SYvDvEKmtuZxptGigdDe+ODv8OoSpBvsMB/+HP4NuWtAS91oaQlEAdUyKaNG2U0fnTP4HAr5lNOksHZh5PuznRc5HXeYLjad9yv208jxxU6tMpz7cP9Px6Mhk8uIhYFUBqQHGVYNKrLT3DISJNiLBVA9TFCvN/R2k1J6bsVk+Sa4gdHNQyTcW44eaMd0bbMkNix9v/NL/JK73WcOrIrzpQN18v61tDLEohgZ4aYlfMOYyrZ1wrOPsyGBpK/F4tbD6FEiIbSEFuQ5DwpAuwYQ97AZ2jROrFQynlObncxoTShkhitp8M0GFbRzQ0fyd5CYct9eSLirjwB0yFi6l0tvZpuKzKJ2cRgK7zylULXhlxXcUTmXJObyIu1d2Lt9WA7OsAL2b8JX6qHVF6yhAQPAG219VwOs4+2x7LGcoGqZg2f8Ty7Qlhvg03EaS+J93mwpVBfLIvjaLWYqoP9RP4G+7C1633dhpaHLqqToVJ2jtStVBOa2JVYlLZxhlkVaZ8r/KceO8uaJLmzY502ZZOLxKf7o0yfGt3RK+V9RVBCyajZM/DHaigq1++aedA+pSzrNH9c0303hR82b0pV80HCzZOP3RQEdtNXpsDm3Inhh3RWT0GIBdvogbKO0tEoA+FZ7VRnnGT8XR/TLcNnF3k1YqQsVSfeg5ae1Bsu5EEjhGwYsqGgsAAUS17jJ2BjqqvHZF7exyZcSIAZYKs2SOCnLH9AdlrqoYr1yFNxMqr7NJ0wn3f2Rhh/V90M3jTT+MvVK14YLqkbOgS06kJLUU/eOM+SWlD7kwecYgC8A6wRlW3+siYJDQ76Pgzd1Wyb5Mwm9o7vPjuDyyk1CW+F71M1WIOAUIHK99OG7vanhge+6fD+v48uQpPjwf8dAbYRmjO8STA5crKrYw/xtGPdNuxylrIgfisIA9fJy+VGZR0VMBjX9sTngiBM/Ey"
`endif