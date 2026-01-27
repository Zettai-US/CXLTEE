QTS ?= ~/opt/unionfs/alt_24_1/

intel_rtile_cxl_top_cxltyp2_ed_example_design/intel_rtile_cxl_top_0_ed/hardware_test_design/cxltyp2_ed.sv: intel_rtile_cxl_top_cxltyp2_ed.ip
	${QTS}/qsys/bin/qsys-generate intel_rtile_cxl_top_cxltyp2_ed.ip --part=AGIB027R29A1E2VR3 -ed=all

intel_rtile_cxl_top_cxltyp2_ed.ip: tcl/intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl
	cp tcl/intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl .
	${QTS}/qsys/bin/qsys-script --script=intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl

clean:
	rm -fr intel_rtile_cxl_top_cxltyp2_ed_example_design intel_rtile_cxl_top_cxltyp2_ed.ip intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl

# Update the RocketChip RTL used by QSYS (provide RTL_FILE=<path-to-top.v>)
.PHONY: rv64-update
rv64-update:
	@if [ -z "$(RTL_FILE)" ]; then echo "Usage: make -C relelase rv64-update RTL_FILE=/path/to/top.v"; exit 1; fi
	install -D "$(RTL_FILE)" qsys/rv64/rv64.v
