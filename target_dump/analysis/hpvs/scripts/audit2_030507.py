import json,re,collections,os
from x86util import disasm
HERE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(HERE)
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
ART=os.path.join(COMP,'artifacts')
EXT=os.path.join(ROOT,'target_dump','modules','extracted')
B=0xffffffffc023e000
T=open(os.path.join(EXT,'hpvs_030507.text.bin'),'rb').read()
syms=json.load(open(os.path.join(ART,'hpvs_030507_syms_repaired.json')))
funcs={}
for k,v in syms.items():
 va=v['value']; sz=v['size']; nm=v['name']
 if not va or not (B<=va<B+len(T)) or sz<=0 or va+sz>B+len(T): continue
 if '__SCT__' in nm: continue
 funcs.setdefault(va,[]).append((nm,sz))
items=[]
for va,lst in sorted(funcs.items()):
 nm,sz=max(lst,key=lambda x:x[1]); items.append((va,sz,nm))
def nop(va): return T[va-B:va-B+6]==b'\x0f\x1f\x44\x00\x00\x90'
ripbad=[]; callbad=[]; brbad=[]; rcount=collections.Counter()
for va,sz,nm in items:
 body=va+6 if nop(va) else va
 end=va+sz
 for x in disasm(T[body-B:end-B],body):
  m=x['mnemonic']; op=x['op_str']; b=x['bytes']
  if 'rip' in op:
   mm=re.search(r'rip ([+-]) 0x([0-9a-f]+)',op)
   if mm:
    d=int(mm.group(2),16)*(1 if mm.group(1)=='+' else -1)
    tgt=(x['addr']+len(b)+d)&0xffffffffffffffff
    ok=(0xffffffff81000000<=tgt<0xffffffffc0300000) or (0xffffffffc0300000<=tgt<0xffffffffc0400000)
    rcount[(m,'ok' if ok else 'bad')]+=1
    if not ok:
     ripbad.append((nm,hex(x['addr']),hex(tgt),b.hex(' '),m+' '+op))
   else:
    ripbad.append((nm,hex(x['addr']),'?',b.hex(' '),m+' '+op))
  if m=='call' or m=='jmp':
   if op.startswith('0x'):
    tgt=int(op,16)
    ok=(0xffffffff81000000<=tgt<0xffffffffc0300000) or (0xffffffffc0300000<=tgt<0xffffffffc0400000)
    if not ok:
     (callbad if m=='call' else brbad).append((nm,hex(x['addr']),hex(tgt),b.hex(' ')))
print('items',len(items))
print('rip counts ok/bad',sum(v for (m,s),v in rcount.items() if s=='ok'),sum(v for (m,s),v in rcount.items() if s=='bad'))
print('ripbad',len(ripbad))
for x in ripbad[:60]: print('RIPBAD',x)
print('callbad',len(callbad))
for x in callbad[:30]: print('CALLBAD',x)
print('jmpbad',len(brbad))
for x in brbad[:30]: print('JMPBAD',x)
# conditional jumps targets
cjb=[]
import re as _re
for va,sz,nm in items:
 body=va+6 if nop(va) else va; end=va+sz
 for x in disasm(T[body-B:end-B],body):
  m=x['mnemonic']
  if m.startswith('j') and m!='jmp' and x['op_str'].startswith('0x'):
   tgt=int(x['op_str'],16)
   if not (B<=tgt<B+len(T)) and not (0xffffffff81000000<=tgt<0xffffffffc0300000):
    cjb.append((nm,hex(x['addr']),hex(tgt)))
print('condjmpbad',len(cjb),cjb[:20])
