"""Bounded, research-local CXLTC001 storage authentication for a TD harness.

This software-only control owns one ephemeral root/epoch and one active object
version. The private catalog is the authority for identity and expected SHA256;
untrusted storage cannot restore it. After catalog loss, create a fresh session
and reimport trusted plaintext. This format makes no original-handoff wire,
hardware, attestation or persistent-storage claim.

Records are exactly 128 header + 4096 ciphertext + 16 tag + 112 zero pad bytes.
AES-GCM authenticates the whole header. Padding is checked separately. All
external buffers are copied to bounded private bytes before inspection or use.
Nothing here logs keys or plaintext; the returned plaintext is excluded from
repr. Python and its crypto bindings do NOT guarantee key/plaintext zeroization.
Callers must keep the session, returned plaintext and any diagnostic dumps within
the trusted boundary. Frozen results are values, not unforgeable capabilities.
"""

from dataclasses import dataclass, field
import hashlib
import hmac
import secrets
import struct
import threading
from typing import Callable, TypeVar

from cryptography.exceptions import InvalidTag
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.ciphers.aead import AESGCM
from cryptography.hazmat.primitives.kdf.hkdf import HKDF


HEADER_SIZE = 128
LOGICAL_LENGTH = 4096
TAG_SIZE = 16
PAD_SIZE = 112
RECORD_SIZE = HEADER_SIZE + LOGICAL_LENGTH + TAG_SIZE + PAD_SIZE
_ENCRYPTED_END = HEADER_SIZE + LOGICAL_LENGTH + TAG_SIZE
_MAGIC = b'CXLTC001'
_NONCE = b'CXLS' + bytes(8)
_KDF_DOMAIN = b'CXLCC-RESEARCH-OBJECT-v1\x00'
_HEADER = struct.Struct('>8s16s16sQQI12s56s')
_Result = TypeVar('_Result')


@dataclass(frozen=True)
class ObjectIdentity:
    epoch: bytes
    object_id: bytes
    version: int
    chunk_index: int
    logical_length: int


@dataclass(frozen=True)
class AuthenticatedObject(ObjectIdentity):
    """Immutable authenticated bytes and the private catalog's expectation."""

    expected_digest: bytes
    plaintext: bytes = field(repr=False)

    @property
    def identity(self) -> ObjectIdentity:
        return ObjectIdentity(self.epoch, self.object_id, self.version,
                              self.chunk_index, self.logical_length)


@dataclass(frozen=True)
class _Catalog:
    identity: ObjectIdentity
    expected_digest: bytes
    record: bytes = field(repr=False)


def _snapshot(value, size: int, label: str) -> bytes:
    """Check the buffer's byte extent before allocating at most size bytes.

    A buffer view bypasses arbitrary __bytes__, __len__ and indexing hooks.
    tobytes also supports bounded, noncontiguous and non-byte-format views.
    """
    try:
        with memoryview(value) as view:
            if view.nbytes != size:
                raise ValueError
            return view.tobytes()
    except (TypeError, ValueError):
        raise ValueError(f'{label} must be a {size}-byte buffer') from None


def _header(identity: ObjectIdentity) -> bytes:
    return _HEADER.pack(_MAGIC, identity.epoch, identity.object_id,
                        identity.version, identity.chunk_index,
                        identity.logical_length, _NONCE, bytes(56))


class StorageSession:
    """One ephemeral session, one object ID, one active immutable version.

    Defaults generate a fresh random root32 and epoch16. Optional root/epoch
    injection is ONLY for synthetic, reproducible fixtures: never reuse injected
    pairs for real data or to resume a lost catalog. Mutable injections are
    privately copied. Each higher version replaces the active catalog; previous
    versions can never be authenticated or sealed again within this session.

    A sealing attempt consumes its version even if encryption raises. In that
    case no record remains active; importing a strictly higher version is needed.
    Invalid arguments and conflicting retries leave a valid catalog intact.
    Methods are serialized, including the synchronous submission callback. That
    callback must not wait for another thread that needs this same session.
    """

    def __init__(self, root=None, epoch=None):
        self._root = _snapshot(secrets.token_bytes(32) if root is None else root,
                               32, 'root')
        self._epoch = _snapshot(secrets.token_bytes(16) if epoch is None else epoch,
                                16, 'epoch')
        self._object_id = None
        self._highest_version = 0
        self._catalog = None
        self._lock = threading.RLock()

    def _key(self, identity: ObjectIdentity) -> bytes:
        # Derive solely from the private catalog/import identity, never storage.
        info = (_KDF_DOMAIN + identity.object_id +
                identity.version.to_bytes(8, 'big'))
        return HKDF(algorithm=hashes.SHA256(), length=32,
                    salt=identity.epoch, info=info).derive(self._root)

    def import_object(self, object_id, version: int, plaintext) -> bytes:
        """Seal one trusted page, or return the cached record for an exact retry.

        Inputs must be buffers of 16 and 4096 bytes and an integer version in
        [1, 2**64 - 1]. No plaintext is retained in the catalog. An exact retry
        decrypts the cached record for byte comparison without resealing it.
        """
        object_id = _snapshot(object_id, 16, 'object ID')
        if type(version) is not int or not 1 <= version < 2**64:
            raise ValueError('version must be a nonzero unsigned 64-bit integer')
        plaintext = _snapshot(plaintext, LOGICAL_LENGTH, 'plaintext')
        with self._lock:
            if self._object_id is not None and object_id != self._object_id:
                raise ValueError('session is bound to a different object ID')
            catalog = self._catalog
            if catalog is not None and version == catalog.identity.version:
                existing = self._authenticate_snapshot(catalog.record)
                if not hmac.compare_digest(existing.plaintext, plaintext):
                    raise ValueError('changed plaintext requires a higher version')
                return catalog.record
            if version <= self._highest_version:
                raise ValueError('stale or consumed version cannot be sealed')

            identity = ObjectIdentity(self._epoch, object_id, version, 0,
                                      LOGICAL_LENGTH)
            expected_digest = hashlib.sha256(plaintext).digest()
            header = _header(identity)
            # Burn the identity before crypto: even a failed seal cannot reuse
            # its key/nonce. Keeping only a high-water mark bounds private state.
            self._object_id = object_id
            self._highest_version = version
            self._catalog = None
            encrypted = AESGCM(self._key(identity)).encrypt(_NONCE, plaintext, header)
            record = header + encrypted + bytes(PAD_SIZE)
            self._catalog = _Catalog(identity, expected_digest, record)
            return record

    def _authenticate_snapshot(self, snapshot: bytes) -> AuthenticatedObject:
        """Called only with a bounded private record and the session lock held."""
        catalog = self._catalog
        if catalog is None:
            raise ValueError('no active trusted catalog')
        identity = catalog.identity
        header = snapshot[:HEADER_SIZE]
        # Canonical equality checks every header byte: magic, complete trusted
        # identity, nonzero version, chunk=0, length=4096, nonce and reserved=0.
        # No attacker-provided field can select a key or an expected digest.
        if not hmac.compare_digest(header, _header(identity)):
            raise ValueError('header does not match the trusted identity or format')
        if snapshot[_ENCRYPTED_END:] != bytes(PAD_SIZE):
            raise ValueError('record padding must be zero')
        try:
            plaintext = AESGCM(self._key(identity)).decrypt(
                _NONCE, snapshot[HEADER_SIZE:_ENCRYPTED_END], header)
        except InvalidTag:
            raise ValueError('storage authentication failed') from None
        digest = hashlib.sha256(plaintext).digest()
        if not hmac.compare_digest(digest, catalog.expected_digest):
            raise ValueError('plaintext digest does not match the trusted catalog')
        return AuthenticatedObject(identity.epoch, identity.object_id,
                                   identity.version, identity.chunk_index,
                                   identity.logical_length, catalog.expected_digest,
                                   plaintext)

    def authenticate(self, record) -> AuthenticatedObject:
        """Snapshot and validate a complete record against the private catalog.

        Size, canonical header and pad, full AES-GCM authentication and expected
        SHA256 must all pass. Rejected inputs raise ValueError without payloads.
        """
        snapshot = _snapshot(record, RECORD_SIZE, 'record')
        with self._lock:
            return self._authenticate_snapshot(snapshot)

    def authenticate_then_submit(
        self, record, callback: Callable[[AuthenticatedObject], _Result]
    ) -> _Result:
        """Authenticate fully before invoking callback once with the frozen value.

        Returns the callback's result; its exceptions propagate without retry.
        No other thread can advance the catalog between verification and submit.
        Driver submission replay policy remains the callback's responsibility.
        """
        with self._lock:
            authenticated = self.authenticate(record)
            return callback(authenticated)
