# CXL Clock - 250MHz for CXL 2.0
create_clock -name cxl_clk -period 4.0 [get_ports cxl_clk]

# System Clock - 100MHz for RISC-V core
create_clock -name sys_clk -period 10.0 [get_ports sys_clk]

# Clock groups
set_clock_groups -asynchronous -group [get_clocks sys_clk] -group [get_clocks cxl_clk]

# I/O delays
set_input_delay -clock cxl_clk -max 1.0 [get_ports m_axi_*]
set_output_delay -clock cxl_clk -max 1.0 [get_ports m_axi_*]
