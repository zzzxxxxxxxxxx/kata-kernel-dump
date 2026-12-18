#!/usr/bin/env python3
import json,collections,os
HERE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(HERE)
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
ART=os.path.join(COMP,'artifacts')
EXT=os.path.join(ROOT,'target_dump','modules','extracted')
E=json.load(open(os.path.join(ART,'hpvs_030507_raw_entries.json')))
res=json.load(open(os.path.join(ART,'hpvs_030507_page_resolved.json')))
T=open(os.path.join(EXT,'hpvs_030507.text.bin'),'rb').read()
B=0xffffffffc023e000
nop=set(B+o for o in range(0,len(T)-6,16) if T[o:o+6]==b'\x0f\x1f\x44\x00\x00\x90')
manual={1:0xffffffffc023e000,64:0xffffffffc0240e20,65:0xffffffffc0240e40,66:0xffffffffc0240ee0,488:0xffffffffc0250000,581:0xffffffffc02500d0,195:0xffffffffc02553f0,197:0xffffffffc0255410,198:0xffffffffc0255420,199:0xffffffffc0255510,200:0xffffffffc02555e0,484:0xffffffffc02555d0,634:0xffffffffc02555f0,135:0xffffffffc0247e40,
262:0xffffffffc0261a00,263:0xffffffffc0261a50,370:0xffffffffc0274900,371:0xffffffffc0274930,262:0xffffffffc0261a00,263:0xffffffffc0261a50,366:0xffffffffc0273d40,365:0xffffffffc0273d00,493:0xffffffffc0274a60}
# non-NOP entries kept at raw value (if valid)
nonnop={61:0xffffffffc0275790,63:0xffffffffc0240e10,269:0xffffffffc0262d90,369:0xffffffffc0274850,395:0xffffffffc0275a14,417:0xffffffffc0275a2c,419:0xffffffffc0275790,553:0xffffffffc0275a1c,631:0xffffffffc0275a24}
multi={13:0xffffffffc023e570,14:0xffffffffc023e5c0,15:0xffffffffc023e610,16:0xffffffffc023e650,17:0xffffffffc023e660,18:0xffffffffc023e6b0,19:0xffffffffc023e700,20:0xffffffffc023e760,21:0xffffffffc023e7c0,22:0xffffffffc023e810,23:0xffffffffc023e860,24:0xffffffffc023e8b0,25:0xffffffffc023e8f0,26:0xffffffffc023e950,27:0xffffffffc023e9b0,28:0xffffffffc023e9f0,39:0xffffffffc023f130,40:0xffffffffc023f160,41:0xffffffffc023f190,46:0xffffffffc023f300,47:0xffffffffc023f340,48:0xffffffffc023f380,49:0xffffffffc023f3c0,54:0xffffffffc02400b0,55:0xffffffffc02400c0,56:0xffffffffc02400d0,79:0xffffffffc0241800,80:0xffffffffc02418e0,91:0xffffffffc0243380,92:0xffffffffc02433a0,93:0xffffffffc02433b0,94:0xffffffffc02433f0,121:0xffffffffc0247500,122:0xffffffffc0247570,123:0xffffffffc02475e0,183:0xffffffffc0254d20,184:0xffffffffc0254da0,214:0xffffffffc025a960,215:0xffffffffc025a970,248:0xffffffffc025df40,249:0xffffffffc025df60,250:0xffffffffc025dff0,301:0xffffffffc026a940,302:0xffffffffc026a960,303:0xffffffffc026a980,304:0xffffffffc026a9a0,318:0xffffffffc026b920,319:0xffffffffc026b980,320:0xffffffffc026b9b0,321:0xffffffffc026b9e0,181:0xffffffffc0254b00,182:0xffffffffc0254c20,185:0xffffffffc0254e10,186:0xffffffffc0254ee0,187:0xffffffffc0254f80,188:0xffffffffc0255000,189:0xffffffffc0255050,190:0xffffffffc0255090,191:0xffffffffc02550d0,192:0xffffffffc02551c0,193:0xffffffffc0255260,194:0xffffffffc0255350,196:0xffffffffc0255400,
# manual trace-area non-NOP starts (confirmed by size/order); use raw anchors where present
# 248..250 etc done
}
mapping={}
for e in E:
 idx=e[0]
 if idx==0: continue
 if idx in manual: v=manual[idx]
 elif idx in multi: v=multi[idx]
 elif idx in nonnop: v=nonnop[idx]
 elif (e[6]&0xff)!=0 and e[6] in nop: v=e[6]
 elif str(idx) in res: v=res[str(idx)]
 else: v=None
 mapping[idx]=v
# idx365 unresolved: keep raw flagged
by=collections.defaultdict(list)
for e in E:
 if e[0]: by[mapping[e[0]]].append(e)
print('unresolved',[(e[0],e[2],hex(e[6])) for e in E if e[0] and mapping[e[0]] is None])
print('dups',[(hex(a),[(e[0],e[2]) for e in l]) for a,l in by.items() if a is not None and len(l)>1])
# check overlap for all sorted (excluding idx365)
addrs=sorted(a for a in by if a is not None)
bad=[]
for i,a in enumerate(addrs):
 nxt=addrs[i+1] if i+1<len(addrs) else B+len(T)
 for e in by[a]:
  if a+e[7]>nxt: bad.append((e[0],e[2],hex(a),hex(e[7]),hex(nxt)))
print('badfit',len(bad),bad[:10])
# gaps
for a,e in sorted((mapping[e[0]],e) for e in E if e[0] and e[0]!=365):
 nxt = None
 for aa in addrs:
  if aa>a: nxt=aa; break
 if nxt is None: nxt=B+len(T)
 end=a+e[7]
 if end+8<nxt:
  print('GAP',e[0],repr(e[2]),hex(a),'end',hex(end),'next',hex(nxt),'len',hex(nxt-end))
json.dump({str(e[0]):{'name':e[2],'value':mapping[e[0]],'size':e[7],'raw_value':e[6],'st_info':e[3],'st_shndx':e[5]} for e in E if e[0]},open(os.path.join(ART,'hpvs_030507_syms_repaired.json'),'w'),indent=1)
print('saved hpvs_030507_syms_repaired.json')
