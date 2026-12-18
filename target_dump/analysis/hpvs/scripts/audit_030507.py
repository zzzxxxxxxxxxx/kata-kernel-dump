import json,collections,sys,os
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
 if not va or not (B<=va<B+len(T)) or sz<=0: continue
 if '__SCT__' in nm or va+sz>B+len(T): continue
 # skip data-ish tiny
 if sz<=8 and ('probestub' in nm or 'SCT' in nm or 'static_call' in nm): continue
 funcs.setdefault(va,[]).append((nm,sz))
# merge aliases pick max size
items=[]
for va,lst in sorted(funcs.items()):
 nm,sz=max(lst,key=lambda x:x[1]); items.append((va,sz,nm,lst))
def is_nop_entry(va):
 o=va-B
 return T[o:o+6]==b'\x0f\x1f\x44\x00\x00\x90'
print('funcs',len(items),'nop entries',sum(is_nop_entry(v) for v,_,_,_ in items))
stats=collections.Counter(); pat=collections.Counter(); ex={}
badfuncs=[]
for va,sz,nm,lst in items:
 body=va+6 if is_nop_entry(va) else va
 end=va+sz
 if end>B+len(T): end=B+len(T)
 ins=disasm(T[body-B:end-B],body)
 cov=ins[-1]['addr']+len(ins[-1]['bytes']) if ins else body
 gap=end-cov
 issues=[]
 for i,x in enumerate(ins):
  b=x['bytes']
  if b[0]==0:
   nb=T[x['addr']-B+1:x['addr']-B+8]
   key=bytes(b[:2]).hex()+'..'
   pat[key]+=1
   ex.setdefault(key,(hex(x['addr']),b.hex(' '),nm,x['mnemonic']+' '+x['op_str']))
   issues.append((x['addr'],b.hex(' '),x['mnemonic']+' '+x['op_str']))
 if gap>0 and T[cov-B:end-B] and T[cov-B]==0:
  stats['gap0']+=1
 if issues:
  stats['badfuncs']+=1; stats['badins']+=len(issues)
  badfuncs.append((va,sz,nm,len(issues),issues[:4],gap,T[cov-B:end-B].hex(' ')))
print('stats',stats)
print('bad funcs',len(badfuncs))
for b in badfuncs[:80]: print('BAD',hex(b[0]),hex(b[1]),repr(b[2]),'n',b[3],'gap',b[5],b[6],'ex',b[4])
print('top patterns')
for k,c in pat.most_common(30): print(c,k,ex[k])
json.dump([{'va':hex(b[0]),'size':b[1],'name':b[2],'n':b[3],'issues':[[hex(a),h,m] for a,h,m in b[4]],'gap':b[5],'gapbytes':b[6]} for b in badfuncs],open(os.path.join(ART,'hpvs_030507_audit.json'),'w'),indent=1)
