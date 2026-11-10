#!/usr/bin/env python3
"""Instruction-set emulation only: complete TEST proofs over actual SPDM C."""
import argparse
import copy
import ctypes as ct
import hashlib
import json
from pathlib import Path
import resource
import signal
import struct
import subprocess

from cryptography.hazmat.primitives.asymmetric import ec
from check_admission import Policy,policy_digest,report_data,possession_digest,point,signature
from check_collateral import TCB,QE,KEYS,signed
from check_enroll import frame,BEGIN,PREPARE,DATA,COMMIT,CHECK
from check_proof import FIELDS,make_quote
from check_x509 import cert,crl,key,sgx,wire,pem

ROOT=Path(__file__).resolve().parents[1]
FIRMWARE=ROOT.parent
MACROS=['-DTD_X509_TEST_ROOT','-DTD_COLLATERAL_TEST_KEY','-DTD_PROOF_TEST_ROOT',
        '-DTD_ADMISSION_TEST_ROOT','-DTD_CONTROL_TEST_ROOT','-DTD_ENROLL_TEST_ROOT']
INCLUDES=['-I'+str(ROOT/'include'),'-I'+str(ROOT/'test'),'-I'+str(FIRMWARE/'cc_host/include'),
          '-I'+str(FIRMWARE/'gpu_verifier/third_party/BearSSL/inc')]
SOURCES=[str(p) for d in [ROOT/'src',FIRMWARE/'cc_host/src'] for p in sorted(d.glob('*.c'))]

def command(cmd,**kwargs):
    return subprocess.run(cmd,check=True,text=True,**kwargs)

def build_capture(out,extra_sources=(),extra_flags=()):
    libpath=out/'capture.so'
    command(['cc','-std=c11','-Wall','-Wextra','-Werror','-O2','-fPIC','-shared',
             *INCLUDES,*MACROS,*extra_flags,*SOURCES,str(ROOT/'test/rv64_fixture.c'),str(ROOT/'test/rv64_host.c'),
             *map(str,extra_sources),
             str(FIRMWARE/'gpu_verifier/third_party/BearSSL/build/libbearssl.a'),'-o',str(libpath)],timeout=120)
    return libpath

def generate(out,scenario_hook=None,extra_sources=(),extra_flags=(),library=None):
    libpath=library or build_capture(out,extra_sources,extra_flags)
    lib=ct.CDLL(str(libpath))
    TRACE=ct.CFUNCTYPE(None,ct.c_void_p,ct.c_size_t,ct.c_void_p,ct.c_size_t,ct.c_int)
    lib.rv_host_trace.argtypes=[TRACE]
    lib.rv_host_open.argtypes=[ct.c_void_p,ct.c_size_t,ct.c_int]
    lib.rv_host_binding.argtypes=[ct.c_void_p]
    lib.rv_host_app.argtypes=[ct.c_void_p,ct.c_size_t,ct.c_void_p,ct.POINTER(ct.c_size_t)]
    records=[]
    def record(req,n,rsp,m,status):records.append((ct.string_at(req,n),ct.string_at(rsp,m),status))
    callback=TRACE(record);lib.rv_host_trace(callback)
    root_name='Intel SGX Root CA';ca_name='Intel SGX PCK Processor CA'
    rootkey,cakey,pckkey=[key(n) for n in (801,802,803)]
    root=cert(root_name,root_name,rootkey,rootkey,1,ca=True,path=1)
    ca=cert(ca_name,root_name,cakey,rootkey,2,ca=True,path=0)
    leaf=cert('Intel SGX PCK Certificate',ca_name,pckkey,cakey,3,sgx_data=sgx())
    chain=pem(leaf)+pem(ca)+pem(root)
    signers=[cert('Intel SGX TCB Signing',root_name,k,rootkey,n) for k,n in zip(KEYS,(4,5))]
    tcb=copy.deepcopy(TCB);tcb['fmspc']=b'FMSPC1'.hex();tcb['pceId']='0001';tcb['tcbLevels']=[tcb['tcbLevels'][0]]
    tcb['tcbLevels'][0]['tcb']['sgxtcbcomponents']=[{'svn':i+1} for i in range(16)]
    tcb['tcbLevels'][0]['tcb']['pcesvn']=513
    base={'root_crl':wire(crl(root_name,rootkey)),'pck_crl':wire(crl(ca_name,cakey)),
          'tcb_info':signed(tcb),'qe_identity':signed(QE,True),
          'tcb_signer':wire(signers[0]),'qe_signer':wire(signers[1])}
    rootbytes=wire(root)
    tdinfo=bytes(16)+hashlib.sha384(b'TEST RV64 TD').digest()+bytes(336)
    identity=hashlib.sha384(b'TEST RV64 FPGA').digest()
    policy=Policy(1,20,0x30,0,1,100,200);policy.tdinfo[:]=tdinfo
    endpoint_key=ec.derive_private_key(811,ec.SECP384R1());endpoint=point(endpoint_key)
    scenarios=[];sizes=[]
    for version,body,bad in [(4,2,''),(5,2,''),(5,3,''),(5,3,'quote'),(5,3,'possession')]:
        records.clear()
        assert lib.rv_host_open(rootbytes,len(rootbytes),0)==0
        binding=ct.create_string_buffer(48);assert lib.rv_host_binding(binding)==0
        def send(op,generation,payload=b'',failure=False):
            plain=frame(op,generation,payload);reply=ct.create_string_buffer(512);n=ct.c_size_t(512)
            status=lib.rv_host_app(plain,len(plain),reply,ct.byref(n))
            if failure:
                assert status and not n.value and records[-1][2]==9
                assert lib.rv_fixture_erased()==1
                return b''
            assert status==0
            result=reply.raw[:n.value]
            assert result[:8]==frame(op|0x80)[:8]
            return result
        begin=len(records);reply=send(BEGIN,0,endpoint)
        generation=struct.unpack_from('<Q',reply,8)[0]
        assert generation==1 and len(reply)==208 and reply[16:48]==b'\x42'*32
        assert reply[48:96]==policy_digest(policy) and reply[96:144]==identity
        report=report_data(policy_digest(policy),identity,binding.raw,reply[16:48],generation,endpoint)
        assert reply[144:]==report
        quote=make_quote(pckkey,chain,version=version,body=body,tdinfo=tdinfo,reportdata=report,
                         service_td=bytes(48) if body==3 else None)
        if bad=='quote':
            quote=bytearray(quote);quote[(48 if version==4 else 54)+(648 if body==3 else 584)+4]^=1;quote=bytes(quote)
        proof=dict(base,quote=quote)
        sig=signature(endpoint_key,possession_digest(report,quote))
        if bad=='possession':sig=sig[:-1]+bytes([sig[-1]^1])
        assert send(PREPARE,generation,struct.pack('<7I',*[len(proof[f]) for f in FIELDS])+sig)==frame(0x82,generation)
        blob=b''.join(proof[f] for f in FIELDS);assert len(blob)<=20480;sizes.append(len(blob))
        data=len(records)
        for offset in range(0,len(blob),2048):
            fragment=blob[offset:offset+2048]
            assert send(DATA,generation,struct.pack('<I',offset)+fragment)==frame(0x83,generation,struct.pack('<I',offset+len(fragment)))
        commit=len(records);reply=send(COMMIT,generation,failure=bool(bad))
        if not bad:
            assert reply==frame(0x84,generation) and lib.rv_fixture_phase()==4 and lib.rv_fixture_clean_proof()==1
            assert send(CHECK,generation)==frame(0x85,generation)
        scenarios.append((records.copy(),begin,data,commit,not bad))
        if scenario_hook and not bad:
            scenario_hook(lib,version,body)
    arrays={};declarations=[]
    def array(blob):
        if not blob:return 'NULL'
        if blob not in arrays:
            name=f'vector_{len(arrays)}';arrays[blob]=name
            declarations.append('static const uint8_t '+name+'[]={'+','.join(f'0x{b:02x}' for b in blob)+'};\n')
        return arrays[blob]
    rootname=array(rootbytes);tables=[];entries=[]
    for i,(messages,begin,data,commit,admitted) in enumerate(scenarios):
        rows=[]
        for request,response,status in messages:
            rows.append('{'+f'{array(request)},{array(response)},{len(request)},{len(response)},{status}'+'}')
        tables.append(f'static const message_t messages_{i}[]={{'+','.join(rows)+'};\n')
        entries.append('{'+f'messages_{i},{len(messages)},{begin},{data},{commit},{int(admitted)}'+'}')
    header='/* GENERATED TEST identities and encrypted transcripts. NEVER a deployment artifact. */\n'
    header+=''.join(declarations)+f'#define TEST_ROOT {rootname}\n'+''.join(tables)
    header+='static const scenario_t SCENARIOS[]={'+','.join(entries)+'};\n'
    (out/'rv64_vectors.h').write_text(header)
    manifest={'scope':'SYNTHETIC_TEST_TRANSCRIPTS','scenarios':len(scenarios),'proof_bytes':sizes,
              'messages':[len(s[0]) for s in scenarios],'unique_vector_bytes':sum(map(len,arrays)),
              'vectors_sha256':hashlib.sha256(header.encode()).hexdigest()}
    (out/'vectors.json').write_text(json.dumps(manifest,indent=2)+'\n')
    print(json.dumps(manifest),flush=True)

def build(out,overflow=False):
    elf=out/('guard-negative.elf' if overflow else 'enrollment.elf')
    command(['riscv64-linux-gnu-gcc','-march=rv64imac_zicsr_zifencei','-mabi=lp64','-mcmodel=medany',
             '-std=c11','-Os','-Wall','-Wextra','-Werror','-ffreestanding','-fno-pie','-fno-stack-protector',
             '-nostdlib','-nostartfiles','-static','-no-pie','-ffunction-sections','-fdata-sections',
             '-Wl,--gc-sections','-Wl,--build-id=none','-Wl,-Map='+str(elf)+'.map',
             '-T'+str(ROOT/'test/rv64_link.ld'),'-I'+str(out),*INCLUDES,*MACROS,
             '-I'+str(FIRMWARE/'baremetal/include'),'-DCC_BAREMETAL',
             *(['-DTEST_STACK_OVERFLOW'] if overflow else []),
             str(ROOT/'test/rv64_start.S'),str(ROOT/'test/rv64_replay.c'),str(ROOT/'test/rv64_fixture.c'),
             *SOURCES,str(FIRMWARE/'baremetal/src/bm_string.c'),
             str(FIRMWARE/'cc_host/build-rv64/libbearssl.a'),'-o',str(elf)],timeout=120)
    return elf

def check_layout(elf):
    """Check ELF64 load ranges directly; do not infer isolation from a log."""
    data=elf.read_bytes()
    assert data[:6]==b'\x7fELF\x02\x01' and struct.unpack_from('<HH',data,16)==(2,243)
    assert struct.unpack_from('<Q',data,24)[0]==0x80040000
    offset=struct.unpack_from('<Q',data,32)[0]
    stride,count=struct.unpack_from('<HH',data,54)
    assert stride==56
    loads=[]
    for i in range(count):
        kind,flags,fileoff,address,physical,filesize,memsize,align=struct.unpack_from('<II6Q',data,offset+i*stride)
        assert kind==1,('unexpected ELF program header',kind)
        assert address==physical and align==4096 and filesize<=memsize and fileoff+filesize<=len(data)
        loads.append((flags,address,filesize,memsize))
    assert len(loads)==3
    text,objects,stack=loads
    assert text[0]==5 and text[1]==0x80040000 and 0<text[3]<=262144 and text[2]==text[3]
    assert objects[0]==6 and objects[1]==0x80080000 and 0<objects[3]<=44*1024
    assert stack==(6,0x8008c000,0,16384)
    for _,address,_,size in loads:
        end=(address+size+4095)&~4095
        assert end<=0x8008b000 or address>=0x8008c000,('mapped stack guard',address,end)
    assert command(['riscv64-linux-gnu-nm','-u',str(elf)],capture_output=True).stdout.strip()==''
    relocations=command(['riscv64-linux-gnu-readelf','-rW',str(elf)],capture_output=True).stdout
    assert 'There are no relocations in this file.' in relocations
    return {'rx_bytes':text[3],'static_rw_bytes':objects[3],'stack_bytes':16384,'unmapped_guard_bytes':4096}

def run(out):
    generate(out)
    elf=build(out)
    layout=check_layout(elf)
    headers=command(['riscv64-linux-gnu-readelf','-lW',str(elf)],capture_output=True).stdout
    (out/'segments.log').write_text(headers)
    command(['riscv64-linux-gnu-size',str(elf)])
    def no_core():resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    result=subprocess.run(['qemu-riscv64',str(elf)],capture_output=True,text=True,timeout=120,preexec_fn=no_core)
    (out/'replay.log').write_text(result.stdout+result.stderr)
    print(result.stdout+result.stderr,end='',flush=True)
    assert result.returncode==0,f'RV64 replay failed: {result.returncode}'
    assert 'RV64 encrypted enrollment replay PASS' in result.stdout
    negative=build(out,True)
    check_layout(negative)
    guard=subprocess.run(['qemu-riscv64',str(negative)],capture_output=True,text=True,timeout=30,preexec_fn=no_core)
    (out/'guard-negative.log').write_text(f'exit={guard.returncode}\n'+guard.stdout+guard.stderr)
    assert guard.returncode==-signal.SIGSEGV,('guard control did not SIGSEGV',guard.returncode)
    print('Expected guard-page violation: SIGSEGV. No production identity or physical hardware tested.',flush=True)
    return {'status':'PASS_EMULATED_RV64_ONLY','guard_negative_exit':guard.returncode,'layout':layout,
            'output':result.stdout,'elf_sha256':hashlib.sha256(elf.read_bytes()).hexdigest(),
            'production_sources_changed':False,'full_runtime_memory_fit':False,'physical_fpga_tested':False}

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--output',type=Path,default=ROOT/'build-rv64-enroll')
    args=parser.parse_args();out=args.output.resolve();out.mkdir(parents=True,exist_ok=True)
    result=run(out);(out/'execution.json').write_text(json.dumps(result,indent=2)+'\n')
