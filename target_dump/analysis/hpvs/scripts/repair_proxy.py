#!/usr/bin/env python3
import struct, json, os
HERE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(HERE)
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
EX_DIR=os.path.join(ROOT,'target_dump','modules','extracted')
OUT=os.path.join(COMP,'artifacts')
TEXT_VA=0xffffffffc0219000; DATA_VA=0xffffffffc0226000; RODATA_VA=0xffffffffc022c000
MOD_VA=0xffffffffc0226dc0

def main():
    t=bytearray(open(EX_DIR+'/hpvs_proxy.text.bin','rb').read())
    d=bytearray(open(EX_DIR+'/hpvs_proxy.data.bin','rb').read())
    r=bytearray(open(EX_DIR+'/hpvs_proxy.rodata.bin','rb').read())
    modoff=MOD_VA-DATA_VA
    symtab,num,strtab,typetab=struct.unpack_from('<4Q',d,modoff+0x390)
    symoff=symtab-DATA_VA; stroff=strtab-DATA_VA
    patches=[]
    syms=[]
    for i in range(num):
        sn,si,so,sh,sv,ss=struct.unpack_from('<IBBHQQ',d,symoff+i*24)
        no=stroff+sn; e=d.find(b'\0',no); nm=d[no:e].decode('latin1')
        # vs_i_create's raw st_size stops inside the epilogue; include its error path (216B total)
        if nm == 'vs_i_create' and ss == 200:
            ss = 216
        syms.append([i,nm,sv,ss,si,sh,sv])
    # repair corrupted symbol values in index order using sequential alignment and entry tests
    def is_entry(va, tolerate_damage=True):
        o=va-TEXT_VA
        if not (0<=o<len(t)-16): return False
        x=t[o:o+16]
        if x[:5]==b'\x0f\x1f\x44\x00\x00': return True
        if tolerate_damage and x[:5] in (b'\x00\x1f\x44\x00\x00',): return True
        if x[:6]==b'\x0f\x1f\x44\x00\x00\x00': return True
        if x[0]==0xe8:
            rel=struct.unpack_from('<i',x,1)[0]
            if ((va+5+rel)&0xffffffffffffffff)==0xffffffff81d051b0: return True
        if x[0]==0x55 and (x[1]==0x48 or x[1]==0x8d): return True  # proxy_exit
        return False
    prev=None
    for rec in syms:
        i,nm,sv,ss,si,sh,orig=rec
        if is_entry(sv):
            prev=(sv,ss)
            continue
        # candidates by zeroed-byte constraints within same page (16B aligned)
        mask=0
        for k in range(8):
            if (orig>>(8*k))&0xff: mask |= 0xff<<(8*k)
        cands=[]
        if ss>0:
            page=orig & ~0xff
            for k in range(1,16):
                c=page+k*16
                if (c&mask)==(orig&mask) and is_entry(c): cands.append(c)
        exp=None
        if prev:
            exp=TEXT_VA+((prev[0]-TEXT_VA+prev[1]+15)&~15)
        if len(cands)==1: new=cands[0]
        elif exp in cands: new=exp
        elif len(cands)>1: new=cands[0]
        else:
            print('UNRESOLVED',i,nm,hex(orig),hex(ss)); new=orig
        if new!=orig:
            print('symfix',i,nm,hex(orig),'->',hex(new))
            rec[2]=new
        prev=(rec[2],ss)
    # code entry patches (only 16-byte aligned symbol starts)
    starts=sorted(set((s[2],s[1],s[3]) for s in syms if s[3]>0 and TEXT_VA<=s[2]<TEXT_VA+len(t)))
    for va,nm,sz in starts:
        o=va-TEXT_VA
        if t[o:o+6]==b'\x00\x1f\x44\x00\x00\x90':
            patches.append((va,0x00,0x0f,'entry NOP first byte zeroed; restore 0f 1f 44 00 00 90','high','entry:'+nm))
            t[o]=0x0f
        elif t[o:o+6]==b'\x0f\x1f\x44\x00\x00\x00':
            patches.append((va+5,0x00,0x90,'entry NOP tail byte zeroed; all intact entries use 0f1f44000090','high','entry:'+nm))
            t[o+5]=0x90
    # write fixed files
    open(OUT+'/hpvs_proxy_fixed.text.bin','wb').write(t)
    open(OUT+'/hpvs_proxy_fixed.data.bin','wb').write(d)
    open(OUT+'/hpvs_proxy_fixed.rodata.bin','wb').write(r)
    json.dump({'patches':[{'va':hex(p[0]),'old':hex(p[1]),'new':hex(p[2]),'reason':p[3],'confidence':p[4],'where':p[5]} for p in patches]}, open(OUT+'/hpvs_proxy_patches.json','w'), indent=1)
    print('code patches',len(patches))
    # write repaired sym list for ELF builder
    json.dump(syms, open(OUT+'/hpvs_proxy_syms_repaired.json','w'), indent=1)
if __name__=='__main__': main()
