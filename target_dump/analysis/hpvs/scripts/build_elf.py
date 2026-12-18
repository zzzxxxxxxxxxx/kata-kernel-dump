#!/usr/bin/env python3
import struct, json, sys, os
HERE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(HERE)
OUT=os.path.join(COMP,'artifacts')
def build(name, segs, outpath, syms):
    # segs: list of (secname, va, bytes, flags)
    # syms list: [idx,name,value,size,info,other,orig] or dict
    segidx={sn:i+1 for i,(sn,va,sd,fl) in enumerate(segs)}
    def sec_for(val):
        for sn,va,sd,fl in segs:
            if va<=val<va+len(sd): return segidx[sn],sn
        return 0,None
    strtab_b=bytearray(b'\0'); sym_entries=[(0,0,0,0,0,0)]; locals_l=[]; globals_l=[]
    for rec in syms:
        if isinstance(rec,dict):
            nm=rec.get('name',''); val=rec['value']; sz=rec.get('size',0); info=rec.get('info',0x12); other=0
        else:
            _,nm,val,sz,info,sh,orig=rec
        if not nm: continue
        si,sn=sec_for(val)
        if si==0: continue
        bind=info>>4; typ=info&0xf
        if sn=='.text' and sz>0: typ=2
        newinfo=(bind<<4)|typ
        no=len(strtab_b); strtab_b+=nm.encode()+b'\0'
        ent=(no,newinfo,0,si,val,sz)
        (locals_l if bind==0 else globals_l).append(ent)
    sym_entries+=locals_l+globals_l
    sh_info=1+len(locals_l)
    shstr=b'\0.text\0.rodata\0.data\0.ro_after_init\0.symtab\0.strtab\0.shstrtab\0'
    def shname(s): return shstr.index(b'\0'+s.encode()+b'\0')+1 if s else 0
    blobs=[]; cur=0x1000; seg_offsets=[]
    for sn,va,sd,fl in segs:
        cur=(cur+0xfff)&~0xfff; seg_offsets.append(cur); blobs.append((cur,sd)); cur+=len(sd)
    cur=(cur+7)&~7; symoff=cur
    symtab_b=b''.join(struct.pack('<IBBHQQ',*e) for e in sym_entries); blobs.append((symoff,symtab_b)); cur+=len(symtab_b)
    stroff=cur; blobs.append((stroff,bytes(strtab_b))); cur+=len(strtab_b)
    shstroff=cur; blobs.append((shstroff,shstr)); cur+=len(shstr); cur=(cur+7)&~7; shoff=cur
    sh=[(0,0,0,0,0,0,0,0,0,0)]
    for i,(sn,va,sd,fl) in enumerate(segs):
        sfl=2
        if sn=='.text': sfl|=4
        if sn in ('.data','.ro_after_init'): sfl|=1
        sh.append((shname(sn),1,sfl,va,seg_offsets[i],len(sd),0,0,0x1000,0))
    symtab_idx=1+len(segs); strtab_idx=symtab_idx+1
    sh.append((shname('.symtab'),2,0,0,symoff,len(symtab_b),strtab_idx,sh_info,8,24))
    sh.append((shname('.strtab'),3,0,0,stroff,len(strtab_b),0,0,1,0))
    sh.append((shname('.shstrtab'),3,0,0,shstroff,len(shstr),0,0,1,0))
    shnum=len(sh); total=shoff+64*shnum; buf=bytearray(total)
    e_ident=b'\x7fELF'+bytes([2,1,1,0])+b'\0'*8
    ehdr=struct.pack('<16sHHIQQQIHHHHHH',e_ident,2,62,1,0,64,shoff,0,64,56,len(segs),64,shnum,shnum-1)
    buf[:64]=ehdr; p=64
    for i,(sn,va,sd,fl) in enumerate(segs):
        pflags=5 if sn=='.text' else (4 if sn=='.rodata' else 6)
        buf[p:p+56]=struct.pack('<IIQQQQQQ',1,pflags,seg_offsets[i],va,va,len(sd),len(sd),0x1000); p+=56
    for o,b in blobs: buf[o:o+len(b)]=b
    p=shoff
    for s in sh:
        buf[p:p+64]=struct.pack('<IIQQIIQQQQ' if False else '<IIQQQQIIQQ',*s); p+=64
    open(outpath,'wb').write(buf)
    print('wrote',outpath,'syms',len(sym_entries)-1,'size',len(buf))
if __name__=='__main__':
    sm=json.load(open(OUT+'/hpvs_proxy_syms_repaired.json'))
    syms=[{'name':r[1],'value':r[2],'size':r[3],'info':r[4]} for r in sm if r[1] and r[2]!=0]
    syms.append({'name':'__this_module','value':0xffffffffc0226dc0,'size':0x4c0,'info':0x11})
    text=open(OUT+'/hpvs_proxy_fixed2.text.bin','rb').read()
    segs=[('.text',0xffffffffc0219000,text,0),
          ('.rodata',0xffffffffc022c000,open(OUT+'/hpvs_proxy_fixed.rodata.bin','rb').read(),0),
          ('.data',0xffffffffc0226000,open(OUT+'/hpvs_proxy_fixed.data.bin','rb').read(),0)]
    build('hpvs_proxy',segs,OUT+'/hpvs_proxy_synth.elf',syms)
    # analysis-only copy: turn __stack_chk_fail calls into ud2 so rz-ghidra
    # does not treat the tail call as returning into the next function
    tb=bytearray(text); n=0
    start=0xffffffffc0219000
    for i in range(len(tb)-5):
        if tb[i]==0xe8:
            rel=struct.unpack('<i',bytes(tb[i+1:i+5]))[0]
            tgt=(start+i+5+rel)&0xffffffffffffffff
            if tgt==0xffffffff81d051b0:
                tb[i:i+5]=b'\x0f\x0b\x90\x90\x90'; n+=1
    print('analysis stack_chk stubs',n)
    segs2=[('.text',0xffffffffc0219000,bytes(tb),0),segs[1],segs[2]]
    build('hpvs_proxy_analysis',segs2,OUT+'/hpvs_proxy_analysis.elf',syms)
