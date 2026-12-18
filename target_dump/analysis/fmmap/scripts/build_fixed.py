#!/usr/bin/env python3
import struct, os
BASE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(BASE)
ART=os.path.join(COMP,'artifacts')
FIX=os.path.join(ART,'fixed')
def build(segs,modva,dbase,outpath):
    data=open(os.path.join(FIX,segs[2][0].strip('.')+'.data.bin'),'rb').read() if False else None
    # segs format [(name, va, bytes)] where data segment is named .data
    data=next(b for n,v,b in segs if n=='.data')
    modoff=modva-dbase
    symtab,num,strtab,typetab=struct.unpack_from('<4Q',data,modoff+0x390)
    raw=[]
    for i in range(num):
        off=symtab-dbase+i*24
        st_name,st_info,st_other,st_shndx,st_value,st_size=struct.unpack_from('<IBBHQQ',data,off)
        so=strtab-dbase+st_name; end=data.find(b'\0',so)
        nm=data[so:end].decode('utf-8','replace')
        raw.append((nm,st_value,st_size,st_info,st_other))
    raw.append(('__this_module',modva,0x4c0,0x11,0))
    segidx={n:i+1 for i,(n,va,sd) in enumerate(segs)}
    def sec_for(val):
        for n,va,sd in segs:
            if va<=val<va+len(sd): return segidx[n],n
        return 0,None
    strtab_b=bytearray(b'\0'); locals_l=[]; globals_l=[]
    for nm,val,sz,info,other in raw:
        if not nm: continue
        si,sn=sec_for(val); bind=info>>4; typ=info&0xf
        if sn=='.text' and sz>0: typ=2
        newinfo=(bind<<4)|typ
        no=len(strtab_b); strtab_b+=nm.encode()+b'\0'
        ent=(no,newinfo,other,si,val,sz)
        (locals_l if bind==0 else globals_l).append(ent)
    sym_entries=[(0,0,0,0,0,0)]+locals_l+globals_l
    sh_info=1+len(locals_l)
    shstr=b'\0.text\0.rodata\0.data\0.ro_after_init\0.symtab\0.strtab\0.shstrtab\0'
    def shname(s): return shstr.index(b'\0'+s.encode()+b'\0')+1 if s else 0
    blobs=[]; cur=0x1000; seg_offsets=[]
    for n,va,sd in segs:
        cur=(cur+0xfff)&~0xfff; seg_offsets.append(cur); blobs.append((cur,sd)); cur+=len(sd)
    cur=(cur+7)&~7; symoff=cur
    symtab_b=b''.join(struct.pack('<IBBHQQ',*e) for e in sym_entries); blobs.append((symoff,symtab_b)); cur+=len(symtab_b)
    stroff=cur; blobs.append((stroff,bytes(strtab_b))); cur+=len(strtab_b)
    shstroff=cur; blobs.append((shstroff,shstr)); cur+=len(shstr); cur=(cur+7)&~7; shoff=cur
    sh=[(0,0,0,0,0,0,0,0,0,0)]
    for i,(n,va,sd) in enumerate(segs):
        sfl=2
        if n=='.text': sfl|=4
        if n in ('.data','.ro_after_init'): sfl|=1
        sh.append((shname(n),1,sfl,va,seg_offsets[i],len(sd),0,0,0x1000,0))
    sh.append((shname('.symtab'),2,0,0,symoff,len(symtab_b),1+len(segs)+1,sh_info,8,24))
    sh.append((shname('.strtab'),3,0,0,stroff,len(strtab_b),0,0,1,0))
    sh.append((shname('.shstrtab'),3,0,0,shstroff,len(shstr),0,0,1,0))
    shnum=len(sh); total=shoff+64*shnum; buf=bytearray(total)
    e_ident=b'\x7fELF'+bytes([2,1,1,0])+b'\0'*8
    buf[:64]=struct.pack('<16sHHIQQQIHHHHHH',e_ident,2,62,1,segs[0][1],64,shoff,0,64,56,len(segs),64,shnum,shnum-1)
    p=64
    for i,(n,va,sd) in enumerate(segs):
        pflags=5 if n=='.text' else (4 if n=='.rodata' else 6)
        buf[p:p+56]=struct.pack('<IIQQQQQQ',1,pflags,seg_offsets[i],va,va,len(sd),len(sd),0x1000); p+=56
    for o,b in blobs: buf[o:o+len(b)]=b
    p=shoff
    for s in sh: buf[p:p+64]=struct.pack('<IIQQQQIIQQ',*s); p+=64
    open(outpath,'wb').write(buf)
    print(f'wrote {outpath} syms={len(sym_entries)-1} orig_syms={num} size={len(buf)}')
if __name__=='__main__':
    segs=[('.text',0xffffffffc0201000,open(FIX+'/fmmap.text.bin','rb').read()),
          ('.rodata',0xffffffffc0206000,open(FIX+'/fmmap.rodata.bin','rb').read()),
          ('.data',0xffffffffc0204000,open(FIX+'/fmmap.data.bin','rb').read()),
          ('.ro_after_init',0xffffffffc0208000,open(FIX+'/fmmap.ro_ai.bin','rb').read())]
    build(segs,0xffffffffc0204300,0xffffffffc0204000,ART+'/fmmap_fixed_synth.elf')
    segs2=[('.text',0xffffffffc020f000,open(FIX+'/virtio_fmmap.text.bin','rb').read()),
           ('.rodata',0xffffffffc0213000,open(FIX+'/virtio_fmmap.rodata.bin','rb').read()),
           ('.data',0xffffffffc0211000,open(FIX+'/virtio_fmmap.data.bin','rb').read())]
    build(segs2,0xffffffffc0211140,0xffffffffc0211000,ART+'/virtio_fmmap_fixed_synth.elf')
