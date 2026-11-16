#!/usr/bin/env python3
"""Check the host register map against actual RTL and generated IP metadata."""
from pathlib import Path
import re
import xml.etree.ElementTree as ET

here = Path(__file__).resolve().parent
root = here.parents[1]
header = (here / 'transport.h').read_text()
rtl = (root / 'hardware_test_design/common/rv64/cxltee_attestation_mailbox.sv').read_text()
names = ['REQ_LEN','REQ_SUBMIT','RESP_LEN','RESP_PENDING','RESP_CONSUME',
         'REQ_OFFSET','REQ_TOTAL','REQ_FLAGS','RESP_OFFSET','RESP_TOTAL','RESP_FLAGS','STATUS']
for name in names:
    c = re.search(r'#define CTMB_' + name + r' 0x([0-9a-f]+)u', header)
    v = re.search(r'localparam logic \[11:0\] ' + name + r" = 12'h([0-9a-f]+);", rtl)
    assert c and v and int(c[1], 16) == int(v[1], 16), name
assert 'parameter integer MAX_MESSAGE_BYTES = 3840' in rtl
assert 'parameter integer MAX_LOGICAL_MESSAGE_BYTES = 8192' in rtl
top = (root / 'hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv').read_text()
assert re.search(r"pf1_bar_attest_hit\s*=\s*pf1_request_valid\s*&&\s*"
                 r"\(ip2csr_avmm_address\[21:12\]\s*==\s*10'h002\)", top)
assert '#define CTMB_BAR_OFFSET 0x2000u' in header
ip = ET.parse(root / 'intel_rtile_cxl_top_cxltyp2_ed.ip')
size = [p for p in ip.iter() if p.attrib.get('parameterId') == 'PF1_BAR01_SIZE']
assert len(size) == 1
assert any(e.tag.endswith('}value') and e.text == '2' for e in size[0])
print('PF1 BAR0 2 MiB, page 2, 12 host registers, frame/logical bounds match RTL/IP')
