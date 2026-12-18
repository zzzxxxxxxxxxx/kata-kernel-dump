import json,struct,sys,os
HERE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(HERE)
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
EXT=os.path.join(ROOT,'target_dump','modules','extracted')
sys.path.insert(0,HERE)
from build_elf import build,OUT
sm=json.load(open(OUT+'/hpvs_030507_syms_repaired.json'))
syms=[]
for k,v in sm.items():
 if not v.get('name'): continue
 syms.append({'name':v['name'],'value':v['value'],'size':v.get('size',0),'info':0x12})
syms.append({'name':'__this_module','value':0xffffffffc02820c0,'size':0x4c0,'info':0x11})
ro=open(os.path.join(EXT,'hpvs_030507.rodata.bin'),'rb').read()
data=open(os.path.join(EXT,'hpvs_030507.data.bin'),'rb').read()
roai=open(os.path.join(EXT,'hpvs_030507.ro_ai.bin'),'rb').read()
text=open(os.path.join(EXT,'hpvs_030507.text.bin'),'rb').read()
segs=[('.text',0xffffffffc023e000,text,0),('.rodata',0xffffffffc0294000,ro,0),('.data',0xffffffffc0277000,data,0),('.ro_after_init',0xffffffffc020a000,roai,0)]
build('hpvs_030507',segs,OUT+'/hpvs_030507_synth.elf',syms)
tb=bytearray(text); start=0xffffffffc023e000; n=0
for i in range(len(tb)-5):
 if tb[i]==0xe8:
  rel=struct.unpack('<i',bytes(tb[i+1:i+5]))[0]
  tgt=(start+i+5+rel)&0xffffffffffffffff
  if tgt==0xffffffff81d051b0:
   tb[i:i+5]=b'\x0f\x0b\x90\x90\x90'; n+=1
print('analysis stack_chk stubs',n)
segs2=[('.text',0xffffffffc023e000,bytes(tb),0),segs[1],segs[2],segs[3]]
build('hpvs_030507_analysis',segs2,OUT+'/hpvs_030507_analysis.elf',syms)
