import ctypes as C
from dataclasses import replace
import unittest
from crypto import Store, AuthenticationError


class CryptoTests(unittest.TestCase):
    def test_pitched_roundtrip_and_every_byte(self):
        for width in (1, 4096, 4097, 65536):
            store = Store()
            source = C.create_string_buffer(bytes((i * 7) % 256 for i in range(width * 3)))
            obj = store.seal(C.addressof(source), width, 3)
            target = C.create_string_buffer(b'\xa7' * ((width + 19) * 3))
            store.open_into(obj, C.addressof(target), width + 19)
            for i in range(3):
                self.assertEqual(target.raw[i*(width+19):i*(width+19)+width], source.raw[i*width:(i+1)*width])
                self.assertEqual(target.raw[i*(width+19)+width:(i+1)*(width+19)], b'\xa7'*19)

    def test_failure_clears_all_rows_and_preserves_guards(self):
        store = Store(); source = C.create_string_buffer(b'x' * 9000)
        obj = store.seal(C.addressof(source), 3000, 3)
        obj.tags[40] = bytes([obj.tags.raw[40] ^ 1])
        target = C.create_string_buffer(b'\xa7' * 9030)
        with self.assertRaises(AuthenticationError): store.open_into(obj, C.addressof(target), 3010)
        for i in range(3):
            self.assertEqual(target.raw[i*3010:i*3010+3000], b'\0'*3000)
            self.assertEqual(target.raw[i*3010+3000:(i+1)*3010], b'\xa7'*10)

    def test_identity_binding_and_nonce_reservation(self):
        store=Store(); source=C.create_string_buffer(b'x'*8192)
        a=store.seal(C.addressof(source),8192); b=store.seal(C.addressof(source),8192)
        self.assertEqual((a.first,b.first,store.counter),(0,2,4))
        out=C.create_string_buffer(8192)
        for changed in (replace(a,object_id=b.object_id),replace(a,first=b.first),replace(a,session=b'x'*16)):
            with self.assertRaises(AuthenticationError): store.open_into(changed,C.addressof(out))

    def test_independent_cryptography_oracle(self):
        from cryptography.hazmat.primitives.ciphers.aead import AESGCM
        store=Store(); source=C.create_string_buffer(b'known independent plaintext')
        obj=store.seal(C.addressof(source),len(source.raw)-1)
        aad=store.session+obj.object_id.to_bytes(8,'big')+bytes(16)+obj.width.to_bytes(8,'big')
        iv=store.prefix.raw+obj.first.to_bytes(8,'big')
        self.assertEqual(AESGCM(store.key.raw).decrypt(iv,obj.ciphertext.raw+obj.tags.raw,aad),source.raw[:-1])

if __name__=='__main__': unittest.main()
