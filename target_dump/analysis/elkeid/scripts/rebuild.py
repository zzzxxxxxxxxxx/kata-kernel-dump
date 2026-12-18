#!/usr/bin/env python3
# Rebuild elkeid patched text, patch lists, and synthetic ELF from original dumps.
import json, os, struct, sys
COMP=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
OUT=os.path.join(COMP,'artifacts')
EXT=os.path.join(ROOT,'target_dump/modules/extracted')
TEXT=os.path.join(EXT,'elkeid.text.bin')
TBASE=0xffffffffc02b1000
PATCHES=json.load(open(os.path.join(OUT,'patch_list.json')))
SYMS=json.load(open(os.path.join(OUT,'symbols.json')))
os.makedirs(OUT, exist_ok=True)
orig=open(TEXT,'rb').read()
assert len(orig)==0x20000
patched=bytearray(orig)
rows=[]
skipped=[]
for p in sorted(PATCHES,key=lambda r:int(r['va'],16)):
    va=int(p['va'],16); off=va-TBASE; nb=bytes.fromhex(p['new'])
    ob=orig[off:off+len(nb)]
    if ob==nb:
        skipped.append({'va':va,'offset':off,'reason':p.get('reason','')})
        continue
    assert len(nb)==1, 'multi-byte patches not expected'
    patched[off:off+len(nb)]=nb
    rows.append({'va':f'0x{va:016x}','file_offset':f'0x{off:x}','old':ob.hex(),'new':nb.hex(),'reason':p.get('reason',''),'confidence':p.get('confidence','')})
open(os.path.join(OUT,'elkeid_text_patched.bin'),'wb').write(patched)
json.dump(rows,open(os.path.join(OUT,'patch_list.json'),'w'),indent=1,ensure_ascii=False)
with open(os.path.join(OUT,'patch_list.csv'),'w') as f:
    f.write('va,file_offset,old,new,confidence,reason\n')
    for r in rows:
        f.write(f"{r['va']},{r['file_offset']},{r['old']},{r['new']},{r['confidence']},\"{r['reason'].replace(chr(34),chr(39))}\"\n")
# Build ELF64 EXEC synthetic module image
rodata=open(os.path.join(EXT,'elkeid.rodata.bin'),'rb').read()
data=open(os.path.join(EXT,'elkeid.data.bin'),'rb').read()
roai=open(os.path.join(EXT,'elkeid.ro_ai.bin'),'rb').read()
assert len(rodata)==0xc000 and len(data)==0x8000 and len(roai)==0x1000
strtab=data[0x60a0:0x60a0+0x15cd]
symtab=bytearray()
for i,s in enumerate(SYMS):
    if i==0:
        symtab += struct.pack('<IBBHQQ',0,0,0,0,0,0); continue
    name=s['name']; st_name=s['st_name']
    # verify strtab has name at st_name
    got=strtab[st_name:].split(b'\0',1)[0].decode('latin1')
    if got!=name: raise SystemExit(f'strtab mismatch {i} {name!r} {got!r}')
    value=s['value']; size=s['size']
    symtab += struct.pack('<IBBHQQ',st_name,0x12,0,1,value,size)
assert len(symtab)==282*24
shstr=b'\0.text\0.rodata\0.data\0.ro_after_init\0.symtab\0.strtab\0.shstrtab\0'
assert len(shstr)==0x3e
off_text=0x1000; off_ro=0x21000; off_data=0x2d000; off_roai=0x35000
off_sym=0x36000; off_str=0x37a70; off_shstr=0x39040; off_sh=0x39080
ehdr=bytearray(64)
ehdr[0:16]=b'\x7fELF\x02\x01\x01\x00'+b'\0'*8
struct.pack_into('<HHIQQQIHHHHHH',ehdr,16,2,62,1,TBASE,64,off_sh,0,64,56,4,64,8,7)
phdrs=bytearray()
for flags,off,va,sz in [(5,off_text,TBASE,0x20000),(4,off_ro,0xffffffffc02db000,0xc000),(6,off_data,0xffffffffc02d2000,0x8000),(6,off_roai,0xffffffffc020c000,0x1000)]:
    phdrs += struct.pack('<IIQQQQQQ',1,flags,off,va,va,sz,sz,0x1000)
shdrs=bytearray()
def sh(name,typ,flags,addr,off,size,link,info,align,entsize):
    return struct.pack('<IIQQQQIIQQ',name,typ,flags,addr,off,size,link,info,align,entsize)
shdrs += sh(0,0,0,0,0,0,0,0,0,0)
shdrs += sh(1,1,6,TBASE,off_text,0x20000,0,0,16,0)
shdrs += sh(7,1,2,0xffffffffc02db000,off_ro,0xc000,0,0,8,0)
shdrs += sh(15,1,3,0xffffffffc02d2000,off_data,0x8000,0,0,8,0)
shdrs += sh(21,1,3,0xffffffffc020c000,off_roai,0x1000,0,0,8,0)
shdrs += sh(36,2,0,0,off_sym,len(symtab),6,1,8,24)
shdrs += sh(44,3,0,0,off_str,len(strtab),0,0,1,0)
shdrs += sh(52,3,0,0,off_shstr,len(shstr),0,0,1,0)
out=bytearray()
out+=ehdr+phdrs
out+=b'\0'*(off_text-len(out)); out+=patched
out+=b'\0'*(off_ro-len(out)); out+=rodata
out+=b'\0'*(off_data-len(out)); out+=data
out+=b'\0'*(off_roai-len(out)); out+=roai
out+=b'\0'*(off_sym-len(out)); out+=symtab
out+=b'\0'*(off_str-len(out)); out+=strtab
out+=b'\0'*(off_shstr-len(out)); out+=shstr
out+=b'\0'*(off_sh-len(out)); out+=shdrs
assert len(out)==off_sh+8*64
open(os.path.join(OUT,'elkeid_synth_fixed.elf'),'wb').write(out)
print('effective patches',len(rows),'skipped noop',len(skipped),'elf size',hex(len(out)))
