"""The native fixture must accept a supplied public 256-bit K2 vector."""

import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from cryptography.hazmat.primitives.ciphers.aead import AESGCM
from cryptography.exceptions import InvalidTag


class CustomK2FixtureTest(unittest.TestCase):
    def test_supplied_k2_encrypts_the_expected_native_record(self):
        script = Path(__file__).with_name('generate_vectors.py')
        key = bytes.fromhex('e7602c447607d68b46799cd0e36a6983'
                            '8a23b76af4460b19729629bf48ec7198')
        with tempfile.TemporaryDirectory() as temporary:
            out = Path(temporary) / 'vectors'
            subprocess.run([sys.executable, str(script), '--output', str(out),
                            '--k2-hex', key.hex()], check=True, capture_output=True)
            manifest = json.loads((out / 'manifest.json').read_text())
            self.assertEqual(manifest['k2'], key.hex())
            record = manifest['records'][0]
            plain = (out / 'plain_0.bin').read_bytes()
            native = (out / 'expected_0.bin').read_bytes()
            self.assertEqual(AESGCM(key).decrypt(bytes.fromhex(record['native_nonce']),
                                              native, None), plain)
            with self.assertRaises(InvalidTag):
                AESGCM(bytes(range(32))).decrypt(bytes.fromhex(record['native_nonce']),
                                                 native, None)


if __name__ == '__main__':
    unittest.main()
