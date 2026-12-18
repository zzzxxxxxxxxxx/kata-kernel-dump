import json,sys
sm=json.load(open('hpvs_030507_syms_repaired.json'))
by={}
for v in sm.values():
 if v.get('name'): by.setdefault(v['name'],[]).append(v)
names=sys.argv[1:]
T=open('/home/zzx/projects/kata-kernel-dump/target_dump/modules/extracted/hpvs_030507.text.bin','rb').read(); B=0xffffffffc023e000
out=[]
for n in names:
 vs=by.get(n)
 if not vs:
  try:
   va=int(n,16)
   vs=[v for v in sm.values() if v['value']==va]
  except: pass
 if not vs: print('#MISSING',n); continue
 v=vs[0]; va=v['value']; sz=v.get('size',0); o=va-B
 body=va+6 if 0<=o<len(T) and T[o:o+6]==b'\x0f\x1f\x44\x00\x00\x90' else va
 out.append('### %s 0x%x 0x%x size=0x%x'%(v['name'],va,body,sz))
 out.append('s 0x%x'%body); out.append('af'); out.append('pdg')
open('key_030507.rz','w').write('\n'.join(out)+'\n')
print('generated',len(out)//4,'funcs')
