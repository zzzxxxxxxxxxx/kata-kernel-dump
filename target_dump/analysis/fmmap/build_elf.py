#!/usr/bin/env python3
import struct, sys, os
BASE=os.path.dirname(os.path.abspath(__file__))
EX='/home/zzx/projects/kata-kernel-dump/target_dump/modules/extracted'

def build(name, segs, modva, dbase, outpath):
    data=open(os.path.join(EX,name+'.data.bin'),'rb').read()
    modoff=modva-dbase
    symtab,num,strtab,typetab=struct.unpack_from('<4Q',data,modoff+0x390)
    raw=[]
    for i in range(num):
        off=symtab-dbase+i*24
        st_name,st_info,st_other,st_shndx,st_value,st_size=struct.unpack_from('<IBBHQQ',data,off)
        so=strtab-dbase+st_name
        end=data.find(b'\0',so)
        nm=data[so:end].decode('utf-8','replace')
        raw.append((nm,st_value,st_size,st_info,st_other))
    raw.append(('__this_module',modva,0x4c0,0x11,0))
    # map each symbol to section index
    segidx={sn:i+1 for i,(sn,va,sd,fl,pt) in enumerate(segs)}
    def sec_for(val):
        for sn,va,sd,fl,pt in segs:
            if va<=val<va+len(sd): return segidx[sn], sn
        return 0, None
    strtab_b=bytearray(b'\0')
    sym_entries=[(0,0,0,0,0,0)]
    nlocal=1
    locals_l=[]; globals_l=[]
    for nm,val,sz,info,other in raw:
        if not nm: continue
        si,sn=sec_for(val)
        bind=info>>4; typ=info&0xf
        if sn=='.text' and sz>0: typ=2
        newinfo=(bind<<4)|typ
        no=len(strtab_b); strtab_b+=nm.encode()+b'\0'
        ent=(no,newinfo,other,si,val,sz)
        if bind==0: locals_l.append(ent)
        else: globals_l.append(ent)
    sym_entries += locals_l + globals_l
    sh_info = 1+len(locals_l)
    shstr=b'\0.text\0.rodata\0.data\0.ro_after_init\0.symtab\0.strtab\0.shstrtab\0'
    def shname(s):
        return shstr.index(b'\0'+s.encode()+b'\0')+1 if s else 0
    placements=[(sn,va,sd,fl) for sn,va,sd,fl,pt in segs]
    blobs=[]
    cur=0x1000
    seg_offsets=[]
    for sn,va,sd,fl in placements:
        cur=(cur+0xfff)&~0xfff
        seg_offsets.append(cur)
        blobs.append((cur,sd))
        cur+=len(sd)
    cur=(cur+7)&~7
    symoff=cur
    symtab_b=b''.join(struct.pack('<IBBHQQ',*e) for e in sym_entries)
    blobs.append((symoff,symtab_b))
    cur+=len(symtab_b)
    stroff=cur
    blobs.append((stroff,bytes(strtab_b)))
    cur+=len(strtab_b)
    shstroff=cur
    blobs.append((shstroff,shstr))
    cur+=len(shstr)
    cur=(cur+7)&~7
    shoff=cur
    sh=[]
    sh.append((0,0,0,0,0,0,0,0,0,0))
    for i,(sn,va,sd,fl) in enumerate(placements):
        sfl=2
        if sn=='.text': sfl|=4
        if sn in ('.data','.ro_after_init'): sfl|=1
        sh.append((shname(sn),1,sfl,va,seg_offsets[i],len(sd),0,0,0x1000,0))
    strtab_idx=1+len(placements)+1
    symtab_idx=1+len(placements)
    sh.append((shname('.symtab'),2,0,0,symoff,len(symtab_b),strtab_idx,sh_info,8,24))
    sh.append((shname('.strtab'),3,0,0,stroff,len(strtab_b),0,0,1,0))
    sh.append((shname('.shstrtab'),3,0,0,shstroff,len(shstr),0,0,1,0))
    shnum=len(sh)
    total=shoff+64*shnum
    buf=bytearray(total)
    e_ident=b'\x7fELF'+bytes([2,1,1,0])+b'\0'*8
    ehdr=struct.pack('<16sHHIQQQIHHHHHH',e_ident,2,62,1,placements[0][1],64,shoff,0,64,56,len(placements),64,shnum,shnum-1)
    buf[:64]=ehdr
    p=64
    for i,(sn,va,sd,fl) in enumerate(placements):
        if sn=='.text': pflags=5
        elif sn=='.rodata': pflags=4
        else: pflags=6
        ph=struct.pack('<IIQQQQQQ',1,pflags,seg_offsets[i],va,va,len(sd),len(sd),0x1000)
        buf[p:p+56]=ph; p+=56
    for o,b in blobs:
        buf[o:o+len(b)]=b
    p=shoff
    for s in sh:
        buf[p:p+64]=struct.pack('<IIQQQQIIQQ',*s); p+=64
    open(outpath,'wb').write(buf)
    print(f'wrote {outpath} syms={len(sym_entries)-1} symtab={num} size={len(buf)}')

if __name__=='__main__':
    segs=[('.text',0xffffffffc0201000,open(EX+'/fmmap.text.bin','rb').read(),0,0),
          ('.rodata',0xffffffffc0206000,open(EX+'/fmmap.rodata.bin','rb').read(),0,0),
          ('.data',0xffffffffc0204000,open(EX+'/fmmap.data.bin','rb').read(),0,0),
          ('.ro_after_init',0xffffffffc0208000,open(EX+'/fmmap.ro_ai.bin','rb').read(),0,0)]
    build('fmmap',segs,0xffffffffc0204300,0xffffffffc0204000,BASE+'/fmmap_synth.elf')
    segs2=[('.text',0xffffffffc020f000,open(EX+'/virtio_fmmap.text.bin','rb').read(),0,0),
          ('.rodata',0xffffffffc0213000,open(EX+'/virtio_fmmap.rodata.bin','rb').read(),0,0),
          ('.data',0xffffffffc0211000,open(EX+'/virtio_fmmap.data.bin','rb').read(),0,0)]
    build('virtio_fmmap',segs2,0xffffffffc0211140,0xffffffffc0211000,BASE+'/virtio_fmmap_synth.elf')