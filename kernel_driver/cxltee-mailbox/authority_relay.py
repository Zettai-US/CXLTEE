#!/usr/bin/env python3
"""TD-side PUBLIC challenge courier. Holds the device open for the session.

Run as root through the operator's pinned guest SSH connection. Binary stdout
and stdin carry a little-endian u32 length followed by the canonical packet.
This process has no signing key, GPU key, plaintext KV or authority verdict.
"""
import os
import struct
import sys


def exact(stream, n):
    out = bytearray()
    while len(out) < n:
        chunk = stream.read(n - len(out))
        if not chunk:
            raise EOFError('authority stream closed')
        out += chunk
    return bytes(out)


def main():
    fd = os.open('/dev/cxltee_authority', os.O_RDWR | os.O_CLOEXEC)
    try:
        while True:
            request = os.read(fd, 369)
            if len(request) not in (160, 369) or request[:8] != b'CTAU0001':
                raise ValueError('invalid kernel public challenge')
            sys.stdout.buffer.write(struct.pack('<I', len(request)) + request)
            sys.stdout.buffer.flush()
            size, = struct.unpack('<I', exact(sys.stdin.buffer, 4))
            if size not in (232, 264):
                raise ValueError('invalid authority reply size')
            reply = exact(sys.stdin.buffer, size)
            if os.write(fd, reply) != len(reply):
                raise OSError('short authority packet write')
            # Do not exit after two replies: close could race kernel receipt of
            # the second reply. The operator retains this public channel until
            # the measured session/test has finished and the provider closes.
    finally:
        os.close(fd)


if __name__ == '__main__':
    main()
