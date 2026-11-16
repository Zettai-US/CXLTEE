"""Private-memory AEAD store; authenticated reads precede any CUDA enqueue."""
import ctypes as C
from dataclasses import dataclass
import os
from pathlib import Path
import threading


class AuthenticationError(ValueError):
    pass


@dataclass
class Sealed:
    ciphertext: object
    tags: object
    first: int
    object_id: int
    width: int
    rows: int
    record: int
    session: bytes


class Store:
    def __init__(self, record=4096):
        if record < 1: raise ValueError('positive record size required')
        self.record = record
        self.key = C.create_string_buffer(os.urandom(32), 32)
        self.prefix = C.create_string_buffer(os.urandom(4), 4)
        self.session = os.urandom(16)
        self.counter = 0
        self.next_object = 0
        self.lock = threading.Lock()
        self.closed = False
        self.lib = C.CDLL(str(Path(__file__).with_name('libaead.so')))
        self.lib.rq_crypt_rows.argtypes = [C.c_void_p, C.c_void_p, C.c_uint64,
            C.c_void_p, C.c_uint64, C.c_void_p, C.c_size_t, C.c_void_p,
            C.c_size_t, C.c_size_t, C.c_size_t, C.c_size_t, C.c_void_p, C.c_int]
        self.lib.rq_crypt_rows.restype = C.c_int

    def seal(self, pointer, width, rows=1, pitch=None):
        if self.closed: raise RuntimeError('store closed')
        if width <= 0 or rows <= 0: raise ValueError('empty object')
        count = rows * ((width + self.record - 1) // self.record)
        with self.lock:
            first, obj = self.counter, self.next_object
            if first + count >= 2**64: raise OverflowError('nonce space exhausted')
            # Burn before encryption, including any failure. Never checkpoint keys/counters.
            self.counter += count
            self.next_object += 1
        sealed = Sealed(C.create_string_buffer(width * rows), C.create_string_buffer(count * 16),
                        first, obj, width, rows, self.record, self.session)
        rc = self.lib.rq_crypt_rows(self.key, self.prefix, first, self.session, obj,
            pointer, pitch or width, sealed.ciphertext, width, width, rows,
            self.record, sealed.tags, 1)
        if rc: raise RuntimeError(f'K1 seal failed ({rc})')
        return sealed

    def open_into(self, sealed, pointer, pitch=None):
        if self.closed: raise RuntimeError('store closed')
        if sealed.session != self.session:
            raise AuthenticationError('session mismatch')
        rc = self.lib.rq_crypt_rows(self.key, self.prefix, sealed.first, self.session,
            sealed.object_id, sealed.ciphertext, sealed.width, pointer,
            pitch or sealed.width, sealed.width, sealed.rows, sealed.record, sealed.tags, 0)
        if rc: raise AuthenticationError(f'K1 authentication failed ({rc}); output cleared')

    def close(self):
        self.closed = True
        C.memset(self.key, 0, 32)
        self.session = b''
