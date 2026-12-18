#!/usr/bin/env python3
import sys, json, subprocess, os
BASE=0xffff87ff81000000
ROOT='/home/zzx/projects/kata-kernel-dump'
ORIG=open(ROOT+'/target_dump/fixed/direct_fixed.bin','rb').read()
def load_overrides():
    d={}
    for f in ['patches.json','cand.json']:
        p=ROOT+'/target_dump/analysis/devpagemap/_work/'+f
        if os.path.exists(p):
            for x in json.load(open(p)):
                d[int(x['va'],16) if isinstance(x.get('va'),str) else x['va']]=int(x['new'],16)
    return d
OV=load_overrides()
def byte(addr):
    if addr in OV: return OV[addr]
    return ORIG[addr-BASE]
def rd(addr,n): return bytes(byte(addr+i) for i in range(n))
def dis1(addr):
    b=rd(addr,15)
    out=subprocess.run(['rz-asm','-d','-D','-a','x86','-b','64','-o',hex(addr),b.hex()],capture_output=True,text=True).stdout
    lines=[l for l in out.splitlines() if l.strip()]
    if not lines: return None
    # first line format: addr size hex mnemonic
    parts=lines[0].split(None,3)
    try: sz=int(parts[1])
    except: return None
    if sz<=0 or sz>15: return None
    mn=parts[3] if len(parts)>3 else ''
    if 'invalid' in mn or mn.startswith('db '): return None
    return sz, b[:sz].hex(' '), mn
def dump(start, count, mark=True):
    addr=start
    for i in range(count):
        r=dis1(addr)
        if not r:
            b=rd(addr,15).hex(' ')
            print(f'!! {addr:#x}: INVALID bytes {b}  (orig {ORIG[addr-BASE]:#04x})')
            # try skip one byte to see next
            addr+=1
            continue
        sz,hx,mn=r
        flag=''
        if mark and any(byte(addr+j)==0 and (addr+j) in OV for j in range(sz)): flag=' *'
        print(f'{addr:#x}: {hx:<45} {mn}{flag}')
        addr+=sz
    print(f'END {addr:#x}')
if __name__=='__main__':
    start=int(sys.argv[1],16); count=int(sys.argv[2]) if len(sys.argv)>2 else 80
    dump(start,count)
