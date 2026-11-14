#!/usr/bin/env python3
"""4-KiB actual CUDA DAX transfer control, with exact byte comparison."""

import json
import torch
from kv_cache import Cuda, HostPool

cuda = Cuda()
pool = HostPool((2048,), True, cuda)
try:
    before = pool.evidence()
    expected = (torch.arange(4096, device="cuda", dtype=torch.int32) * 37 + 11).to(
        torch.uint8
    )
    readback = torch.empty_like(expected)
    cuda.copy(pool.tensor.data_ptr(), 4096, expected.data_ptr(), 4096, 4096, 1, 2)
    cuda.copy(readback.data_ptr(), 4096, pool.tensor.data_ptr(), 4096, 4096, 1, 1)
    cuda.sync()
    assert torch.equal(readback, expected), "GPU-DAX-GPU data mismatch"
    host_bytes = pool.tensor.view(torch.uint8)
    assert torch.equal(host_bytes, expected.cpu()), (
        "CPU view differs from GPU-written CXL bytes"
    )
    # A source intervention changes the actual DAX byte, then the GPU sees it.
    old = int(host_bytes[0])
    host_bytes[0] = old ^ 1
    cuda.copy(readback.data_ptr(), 4096, pool.tensor.data_ptr(), 4096, 4096, 1, 1)
    cuda.sync()
    modified = expected.clone()
    modified[0] ^= 1
    assert torch.equal(readback, modified), "GPU did not observe changed CXL source"
    print(
        json.dumps(
            {
                "status": "CUDA_PHYSICAL_DAX_COPY_AND_SOURCE_INTERVENTION_PASS",
                "bytes": 4096,
                "source": before,
                "cc_mode": "OFF",
                "gpu_authentication_proven": False,
                "fpga_record_production": False,
            },
            indent=2,
        )
    )
finally:
    pool.close()
