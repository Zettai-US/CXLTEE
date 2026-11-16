"""Software output ownership for the RQ3 collector and RQ4 software cases.

All metadata lives in TD memory. This is not the FPGA's lease implementation.
GPU completion must be established by the caller before complete() is called.
"""
from dataclasses import dataclass
import threading


class Rejected(ValueError): pass


@dataclass(frozen=True)
class Token:
    session: bytes
    epoch: int
    request: int


class Lease:
    def __init__(self,session):
        self.session=session;self.epoch=1;self.last=-1;self.token=None
        self.state='FREE';self.revoked=False;self.lock=threading.RLock()
    def claim(self,session,epoch,request):
        with self.lock:
            if session!=self.session:raise Rejected('cross-session')
            if epoch!=self.epoch:raise Rejected('stale-generation')
            if request<=self.last:raise Rejected('replay')
            if self.revoked:raise Rejected('revoked')
            if self.state!='FREE':raise Rejected('slot-not-retired')
            self.last=request;self.token=Token(session,epoch,request);self.state='WRITING';return self.token
    def check(self,token,state):
        if token!=self.token or token.epoch!=self.epoch:raise Rejected('stale-token')
        if self.state!=state:raise Rejected('unexpected-state-'+self.state)
    def publish(self,token):
        with self.lock:
            self.check(token,'WRITING')
            if self.revoked:raise Rejected('revoked')
            self.state='READY'
    def submit(self,token):
        with self.lock:
            self.check(token,'READY')
            if self.revoked:raise Rejected('revoked')
            self.state='PENDING'
    def complete(self,token):
        with self.lock:
            self.check(token,'PENDING');self.state='DRAINED_REVOKED' if self.revoked else 'DONE'
    def output(self,token):
        with self.lock:
            self.check(token,'DONE')
            if self.revoked:raise Rejected('revoked')
    def retire(self,token):
        with self.lock:
            if self.state not in ('DONE','DRAINED_REVOKED'):raise Rejected('not-drained')
            self.check(token,self.state);self.state='FREE';self.token=None
    def revoke(self):
        with self.lock:self.revoked=True
    def reset_writer(self):
        with self.lock:
            if self.state!='WRITING':raise Rejected('reset-requires-CPU-writer-no-GPU-request')
            self.epoch+=1;self.token=None;self.state='FREE'
