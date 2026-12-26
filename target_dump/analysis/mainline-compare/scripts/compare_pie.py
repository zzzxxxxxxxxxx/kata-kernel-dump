#!/usr/bin/env python3
import argparse, bisect, csv, difflib, json, mmap, os, re, struct, sys
from collections import defaultdict, Counter

REPO = '/home/zzx/kata-kernel-dump'
sys.path.insert(0, os.path.join(REPO, 'target_dump/analysis/hpvs/scripts'))
from x86util import disasm

NUM_RE = re.compile(r'(?<![A-Za-z0-9_])-?(?:0x[0-9a-fA-F]+|[0-9]+)(?![A-Za-z0-9_])')
TARGET_ADDR_NAMES = defaultdict(list)
IS_BRANCH = lambda mn: mn in ('call','jmp') or (mn.startswith('j') and len(mn)>1) or mn.startswith('loop')

def u16(d,o): return struct.unpack_from('<H',d,o)[0]
def u32(d,o): return struct.unpack_from('<I',d,o)[0]
def u64(d,o): return struct.unpack_from('<Q',d,o)[0]
def s32(d,o): return struct.unpack_from('<i',d,o)[0]

class Elf:
    def __init__(self, path):
        self.path=path
        self.fd=open(path,'rb')
        self.data=mmap.mmap(self.fd.fileno(),0,access=mmap.ACCESS_READ)
        d=self.data
        self.e_shoff=u64(d,0x28); self.e_shentsize=u16(d,0x3a); self.e_shnum=u16(d,0x3c); self.e_shstrndx=u16(d,0x3e)
        self.e_phoff=u64(d,0x20); self.e_phentsize=u16(d,0x36); self.e_phnum=u16(d,0x38)
        self.sections=[]
        for i in range(self.e_shnum):
            o=self.e_shoff+i*self.e_shentsize
            name,typ,flags,addr,off,size,link,info,align,entsize=struct.unpack_from('<IIQQQQIIQQ',d,o)
            self.sections.append({'idx':i,'name_off':name,'type':typ,'flags':flags,'addr':addr,'offset':off,'size':size,'link':link,'info':info,'align':align,'entsize':entsize})
        shstr=self.sections[self.e_shstrndx]
        self.shstr=bytes(d[shstr['offset']:shstr['offset']+shstr['size']])
        for s in self.sections: s['name']=self._cstr(self.shstr,s['name_off'])
        self.phdrs=[]
        for i in range(self.e_phnum):
            o=self.e_phoff+i*self.e_phentsize
            p_type,p_flags,p_offset,p_vaddr,p_paddr,p_filesz,p_memsz,p_align=struct.unpack_from('<IIQQQQQQ',d,o)
            self.phdrs.append({'type':p_type,'offset':p_offset,'vaddr':p_vaddr,'filesz':p_filesz,'memsz':p_memsz})
        symtab=next((s for s in self.sections if s['type']==2),None)
        if symtab is None: raise RuntimeError('no symtab in '+path)
        strtab=self.sections[symtab['link']]
        strs=bytes(d[strtab['offset']:strtab['offset']+strtab['size']])
        self.symbols=[]
        self.sym_by_idx=[]
        entsize=symtab['entsize'] or 24
        n=symtab['size']//entsize
        for j in range(n):
            o=symtab['offset']+j*entsize
            st_name,st_info,st_other,st_shndx,st_value,st_size=struct.unpack_from('<IBBHQQ',d,o)
            name=self._cstr(strs,st_name) if st_name else ''
            typ=st_info&0xf; bind=st_info>>4
            rec={'name':name,'addr':st_value,'size':st_size,'bind':bind,'type':typ,'shndx':st_shndx}
            self.sym_by_idx.append(rec)
            if not name: continue
            self.symbols.append(rec)
        self.by_name=defaultdict(list)
        for s in self.symbols: self.by_name[s['name']].append(s)
        self.addr_names=defaultdict(set)
        for s in self.symbols:
            self.addr_names[(s['shndx'],s['addr'])].add(s['name'])
        # SHT_RELA relocations: target_section_idx -> offset -> (symname, addend, rtype)
        self.relocs=defaultdict(dict)
        self.relocs_detail=defaultdict(dict)
        for sec in self.sections:
            if sec['type']!=4: continue
            entsize=sec['entsize'] or 24
            cnt=sec['size']//entsize
            for k in range(cnt):
                off=sec['offset']+k*entsize
                r_offset,r_info,r_addend=struct.unpack_from('<QQq',d,off)
                symidx=r_info>>32; rtype=r_info&0xffffffff
                symrec=self.sym_by_idx[symidx] if symidx<len(self.sym_by_idx) else {'name':'','addr':0,'shndx':0}
                symname=symrec['name']
                self.relocs[sec['info']][r_offset]=(symname,r_addend,rtype)
                self.relocs_detail[sec['info']][r_offset]=(symrec,r_addend,rtype)
    @staticmethod
    def _cstr(b,off):
        e=b.find(b'\x00',off)
        if e<0: e=len(b)
        return b[off:e].decode('utf-8','replace')
    def section(self,name):
        for s in self.sections:
            if s['name']==name: return s
        return None
    def sec_bytes(self,s):
        return self.data[s['offset']:s['offset']+s['size']]
    def addr_bytes(self,addr,n):
        for p in self.phdrs:
            if p['type']==1 and p['vaddr']<=addr and addr+n<=p['vaddr']+p['filesz']:
                off=p['offset']+(addr-p['vaddr']); return bytes(self.data[off:off+n])
        for s in self.sections:
            if s['flags']&2 and s['addr']<=addr and addr+n<=s['addr']+s['size']:
                off=s['offset']+(addr-s['addr']); return bytes(self.data[off:off+n])
        raise KeyError('address not mapped %x + %d'%(addr,n))

def load_target(kimage, map_path):
    lines=[]
    runtime_base=None
    for line in open(map_path):
        p=line.split()
        if len(p)!=3: continue
        addr=int(p[0],16); typ=p[1]; name=p[2]
        lines.append((addr,typ,name))
        if name in ('_text','_stext') and runtime_base is None: runtime_base=addr
    static_base=0xffffffff81000000
    slide=static_base-runtime_base
    et=None
    for addr,typ,name in lines:
        if name=='_etext' and addr+slide>static_base: et=addr+slide
    entries=[]
    for addr,typ,name in lines:
        sa=addr+slide
        if static_base<=sa<et and typ in ('T','t','W','w'):
            entries.append({'addr':sa,'runtime':addr,'type':typ,'name':name})
    by_addr=defaultdict(list); by_name=defaultdict(list)
    TARGET_ADDR_NAMES.clear()
    for e in entries:
        by_addr[e['addr']].append(e); by_name[e['name']].append(e)
        TARGET_ADDR_NAMES[e['addr']].append(e['name'])
    addrs=sorted(by_addr)
    for i,a in enumerate(addrs):
        nxt=addrs[i+1] if i+1<len(addrs) else et
        for e in by_addr[a]: e['span']=nxt-a
    img=open(kimage,'rb').read()
    return entries,by_name,static_base,et,slide,img

def insns(raw,addr):
    if not raw: return []
    return disasm(raw,addr)

DIRECT_RE = re.compile(r'^0x[0-9a-fA-F]+$')

def direct_target(ins):
    s=ins['op_str'].strip()
    if DIRECT_RE.match(s):
        return int(s,16)
    return None

def target_insns(e,sb,img):
    off=e['addr']-sb
    raw=img[off:off+e['span']]
    allins=insns(raw,e['addr'])
    if not allins: return []
    # Linear disassembly keeps out-of-line static-branch blocks that follow a ret.
    # Trim at a subsequent aligned 6-byte-NOP function prefix (discarded weak
    # syscall stubs retained in .text without symbols).
    cut=len(allins)
    for idx in range(1,len(allins)):
        i=allins[idx]
        if (i['addr']-e['addr'])%16: continue
        # preceding non-nop instruction must have terminated this function
        j=idx-1; prev=None
        while j>=0:
            if allins[j]['mnemonic'] not in ('nop','int3'):
                prev=allins[j]; break
            j-=1
        if prev is None or prev['mnemonic'] not in ('ret','retf','iret','iretq','lret','jmp'):
            continue
        # candidate must begin a 6-byte NOP prefix
        k=idx; n=0
        while k<len(allins) and n<6 and allins[k]['mnemonic']=='nop' and allins[k]['addr']==i['addr']+n:
            n+=allins[k]['size']; k+=1
        if n==6:
            cut=idx
            break
    out=allins[:cut]
    while out and out[-1]['mnemonic'] in ('nop','int3'):
        out.pop()
    for i in out:
        if IS_BRANCH(i['mnemonic']):
            t=direct_target(i)
            if t is not None and TARGET_ADDR_NAMES.get(t):
                i['branch_syms']=frozenset(TARGET_ADDR_NAMES[t])
    return out

def mainline_insns(m,elf,text_mode):
    if m['size']<=0: return []
    if text_mode:
        return insns(elf.addr_bytes(m['addr'],m['size']),m['addr'])
    s=elf.sections[m['shndx']]
    off=s['offset']+m['addr']
    ins=insns(bytes(elf.data[off:off+m['size']]),m['addr'])
    rel=elf.relocs.get(m['shndx'])
    if rel:
        for i in ins:
            # attach relocation whose offset falls inside this instruction
            for ro in range(i['addr'],i['addr']+i['size']):
                if ro in rel:
                    i['reloc']=rel[ro]
                    break
            if 'reloc' in i and IS_BRANCH(i['mnemonic']):
                symname=i['reloc'][0]
                if symname and not symname.startswith('.'):
                    i['branch_syms']=frozenset([symname])
            elif IS_BRANCH(i['mnemonic']) and 'branch_syms' not in i:
                dt=direct_target(i)
                if dt is not None:
                    names=elf.addr_names.get((m['shndx'],dt))
                    if names:
                        i['branch_syms']=frozenset(names)
    return ins

def is_ftrace_call(ins):
    return bool(ins) and ins[0]['mnemonic']=='call' and '[rip' in ins[0]['op_str']

def normalize_pair(tt,mt):
    if tt and tt[0]['mnemonic']=='nop' and is_ftrace_call(mt):
        mt=mt[1:]
        while tt and tt[0]['mnemonic']=='nop':
            tt=tt[1:]
    elif is_ftrace_call(tt) and is_ftrace_call(mt):
        tt=tt[1:]; mt=mt[1:]
        while tt and tt[0]['mnemonic']=='nop': tt=tt[1:]
    elif tt and tt[0]['mnemonic']=='nop' and mt and mt[0]['mnemonic']=='call':
        # non-PIE target/old path: call __fentry__
        mt=mt[1:]
        while tt and tt[0]['mnemonic']=='nop': tt=tt[1:]
    while tt and tt[-1]['mnemonic'] in ('nop','int3'): tt=tt[:-1]
    while mt and mt[-1]['mnemonic'] in ('nop','int3'): mt=mt[:-1]
    return tt,mt

REG_TOKEN_RE=re.compile(r'(?<![A-Za-z0-9_])(?:r(?:1[0-5]|[89]|[abcd]x|[bs]p|[sd]i)|e(?:ax|bx|cx|dx|si|di|bp|sp)|[abcd][lh]|rip)(?![A-Za-z0-9_])')

def reg_norm_same(tt,mt):
    """True if instruction sequences differ only by GPR naming / stack-slot offsets."""
    if len(tt)!=len(mt): return False
    def norm(ins):
        tok=sem_token(ins)
        if tok[1]!='op': return tok
        op=tok[2]
        op=re.sub(r'\[rsp(?:\s*[+-]\s*(?:0x[0-9a-fA-F]+|[0-9]+))?\]','[STACK]',op)
        op=re.sub(r'\[rbp(?:\s*[+-]\s*(?:0x[0-9a-fA-F]+|[0-9]+))?\]','[FRAME]',op)
        op=REG_TOKEN_RE.sub('R',op)
        return (tok[0],'op',op)
    return sem_equal([norm(x) for x in tt],[norm(x) for x in mt])

REG_RE = re.compile(r'^(?:[re]?(?:[abcd]x|si|di|bp|sp)|r(?:[89]|1[0-5])[bwd]?|[abcd][lh])$')

def canon_shape(ins):
    out=[]
    for i in ins:
        op=i['op_str']
        op=NUM_RE.sub('#',op)
        op=re.sub(r'\[\s*rip\s*[+-]\s*#\s*\]','[rip + #]',op)
        op=op.replace('[rip]','[rip + #]')
        op=re.sub(r'gs:\[(?:rip \+ )?#\]','gs:[#]',op)
        op=re.sub(r'fs:\[(?:rip \+ )?#\]','fs:[#]',op)
        out.append((i['mnemonic'],op))
    return out

def sem_token(ins):
    mn=ins['mnemonic']; op=ins['op_str'].strip()
    if IS_BRANCH(mn):
        bs=ins.get('branch_syms')
        if bs:
            if all(n.startswith('__x86_indirect_thunk_') for n in bs):
                regs={n[len('__x86_indirect_thunk_'):] for n in bs}
                if len(regs)==1:
                    return (mn,'indirect',next(iter(regs)))
            return (mn,'sym',frozenset(bs))
        if ins.get('reloc'):
            symname=ins['reloc'][0]
            if symname.startswith('__x86_indirect_thunk_'):
                return (mn,'indirect',symname[len('__x86_indirect_thunk_'):])
            if symname and not symname.startswith('.'):
                return (mn,'sym',frozenset([symname]))
        if REG_RE.match(op):
            return (mn,'indirect',op)
        # direct branch to an unresolved/local address is layout noise
        return (mn,'rel','')
    # non-branch operand
    if ins.get('reloc') and 'rip' not in op:
        op=NUM_RE.sub('addr:#',op)
    # canonicalize RIP-relative displacement and per-cpu segment operands
    op=re.sub(r'rip\s*[+-]\s*0x[0-9a-fA-F]+','rip + #',op)
    op=re.sub(r'\[\s*rip\s*\]','[rip + #]',op)
    op=re.sub(r'gs:\[rip \+ #\]','gs:[#]',op)
    op=re.sub(r'fs:\[rip \+ #\]','fs:[#]',op)
    op=re.sub(r'gs:\[0x0\]','gs:[#]',op)
    op=re.sub(r'fs:\[0x0\]','fs:[#]',op)
    def hexnorm(m):
        s=m.group(0)
        try: v=int(s,0)
        except Exception: return s
        if v>=0xffffffff80000000 or v>=0xffff000000000000:
            return 'addr:#'
        return str(v)
    op=NUM_RE.sub(hexnorm,op)
    op=re.sub(r'gs:\[[^\]]*\]','gs:[#]',op)
    op=re.sub(r'fs:\[[^\]]*\]','fs:[#]',op)
    return (mn,'op',op)

def sem_seq(ins):
    return [sem_token(i) for i in ins]

def sem_equal(a,b):
    if len(a)!=len(b): return False
    for x,y in zip(a,b):
        if x[0]!=y[0] or x[1]!=y[1]: return False
        if x[1]=='sym':
            if not (x[2]&y[2]): return False
        else:
            if x[2]!=y[2]: return False
    return True

def ops_of(ins): return [(i['mnemonic'],i['op_str']) for i in ins]
def shape_of(ins): return canon_shape(ins)

def classify(tt,mt):
    if not tt and not mt: return 'empty'
    tb=b''.join(i['bytes'] for i in tt); mb=b''.join(i['bytes'] for i in mt)
    if tb==mb: return 'same_bytes'
    if ops_of(tt)==ops_of(mt): return 'same_asm'
    if sem_equal(sem_seq(tt),sem_seq(mt)): return 'same_sem'
    if [x[0] for x in ops_of(tt)]==[x[0] for x in ops_of(mt)]: return 'diff_operand'
    return 'diff_code'

def tokens(ins):
    return [m+' '+NUM_RE.sub('#',o) for m,o in ops_of(ins)]

def load_mainline(elf):
    # detect ET_REL: no PT_LOAD
    text_mode=any(p['type']==1 for p in elf.phdrs)
    if text_mode:
        sect=elf.section('.text')
        entries=[s for s in elf.symbols if s['type']==2 and s['size']>0 and s['shndx']==sect['idx']]
        return entries,True
    skip={'.init.text','.exit.text','.altinstr_replacement','.altinstr_aux'}
    allowed={s['idx'] for s in elf.sections if (s['flags']&4) and s['size']>0 and s['name'] not in skip}
    entries=[s for s in elf.symbols if s['size']>0 and s['type'] in (0,2) and s['shndx'] in allowed]
    return entries,False

def object_patch_sites(elf):
    specs=[('.altinstructions',14,0,'alt'),
           ('.retpoline_sites',4,0,'retpoline'),
           ('.return_sites',4,0,'return'),
           ('.call_sites',4,0,'call'),
           ('.static_call_sites',8,0,'static_call'),
           ('__jump_table',16,0,'jump_label'),
           ('.parainstructions',16,0,'paravirt')]
    out=[]
    for secname,step,field,ptype in specs:
        sec=elf.section(secname)
        if not sec or not sec['size']: continue
        rel=elf.relocs_detail.get(sec['idx'],{})
        for off in range(0,sec['size']-step+1,step):
            r=rel.get(off+field)
            if not r: continue
            sym,add,rt=r
            shndx=sym['shndx']
            if shndx<=0 or shndx>=len(elf.sections): continue
            tsec=elf.sections[shndx]
            if not (tsec['flags']&4): continue
            target=sym['addr']+add
            if 0<=target<tsec['size']:
                if ptype=='alt':
                    ln=elf.data[sec['offset']+off+12]
                elif ptype=='paravirt':
                    ln=elf.data[sec['offset']+off+9]
                else:
                    raw=bytes(elf.data[tsec['offset']+target:tsec['offset']+target+15])
                    dis=disasm(raw,tsec['addr']+target)
                    ln=dis[0]['size'] if dis else 5
                if not ln: ln=5
                out.append((shndx,target,ptype,ln))
    return out

def map_sites_to_functions(sites, entries):
    bysec=defaultdict(list)
    for m in entries:
        bysec[m['shndx']].append(m)
    starts_by_sec={}
    for shndx,arr in bysec.items():
        arr.sort(key=lambda s:(s['addr'],s['name']))
        starts_by_sec[shndx]=[s['addr'] for s in arr]
    out=defaultdict(set)
    for shndx,a,t,ln in sites:
        arr=bysec.get(shndx)
        if not arr: continue
        starts=starts_by_sec[shndx]
        i=bisect.bisect_right(starts,a)-1
        if i<0: continue
        start=arr[i]['addr']
        # multiple symbols can alias the same start address (e.g. __memcpy/memcpy)
        for m in arr:
            if m['addr']!=start: continue
            if a < m['addr']+m['size']:
                out[(m['name'],m['shndx'],m['addr'])].add((a,ln,t))
    return out

def patch_masked_same(tt,mt,t,m,sites):
    """Compare semantic token sequences after masking recognized runtime patch sites."""
    if not sites or not tt or not mt: return None
    base_t=tt[0]['addr']; base_m=mt[0]['addr']
    ranges=[]
    for a,ln,typ in sites:
        # site addresses are relative to the mainline function start
        off=a-base_m
        if off<0 or off>=m['size']: continue
        end=min(off+ln,m['size'])
        ranges.append((off,end,typ))
    if not ranges: return None
    ranges.sort()
    merged=[]
    for s,e,typ in ranges:
        if merged and s<merged[-1][1]:
            ps,pe,pt=merged[-1]; nt=pt|{typ}
            merged[-1]=(ps,max(pe,e),nt)
        else:
            merged.append((s,e,{typ}))
    def build(ins,base):
        items=[]
        for x in ins:
            off=x['addr']-base
            sz=x['size']
            if any(off<e and off+sz>s for s,e,_ in merged): continue
            items.append((off,0,sem_token(x)))
        for s,e,types in merged:
            items.append((s,1,('patch','patch','%d:%d:%s'%(s,e,','.join(sorted(types))))))
        items.sort(key=lambda z:(z[0],z[1]))
        return tuple(x[2] for x in items)
    a=build(tt,base_t); b=build(mt,base_m)
    return sem_equal(a,b)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--vmlinux',default='/tmp/kbuild/linux-6.6.95/vmlinux')
    ap.add_argument('--kimage',default=os.path.join(REPO,'target_dump/kimage.full.bin'))
    ap.add_argument('--map',default=os.path.join(REPO,'target_dump/symbols/symbols.runtime.map'))
    ap.add_argument('--out-dir',default='/tmp/kbuild/compare_pie_out')
    ap.add_argument('--patches-tsv',default='/tmp/kbuild/compare_out/function_compare.tsv')
    args=ap.parse_args()
    os.makedirs(args.out_dir,exist_ok=True)
    te,tbn,sb,et,slide,img=load_target(args.kimage,args.map)
    elf=Elf(args.vmlinux)
    m_entries,text_mode=load_mainline(elf)
    print('target symbols',len(te),'unique addrs',len(set(e['addr'] for e in te)))
    print('mainline symbols',len(m_entries),'text_mode',text_mode)
    m_by_name=defaultdict(list)
    for m in m_entries: m_by_name[m['name']].append(m)
    all_main_names={s['name'] for s in elf.symbols if s['name']}
    # optional patchsite names from non-PIE tsv
    patch_by_name={}
    if args.patches_tsv and os.path.exists(args.patches_tsv):
        for r in csv.DictReader(open(args.patches_tsv),delimiter='\t'):
            if r.get('patchsites'): patch_by_name.setdefault(r['name'],set()).update(r['patchsites'].split(','))
    patch_by_key={}
    if not text_mode:
        sites=object_patch_sites(elf)
        patch_by_key=map_sites_to_functions(sites,m_entries)
    print('object patch sites',len(sites),'mapped functions',len(patch_by_key),
              'types',dict(Counter(t for _,_,t,_ in sites)))
    records=[]; cat_counts=Counter(); cat2_counts=Counter(); cat3_counts=Counter(); cat_patch=Counter(); target_only=[]; mainline_only=[]; paired=0
    labels=[]; target_dups=[]; mainline_dups=[]
    all_names=sorted(set(tbn)|set(m_by_name))
    for name in all_names:
        ts=sorted(tbn.get(name,[]),key=lambda e:e['addr'])
        ms=sorted(m_by_name.get(name,[]),key=lambda s:s['addr'])
        pairs=[]
        if ts and ms:
            if len(ts)==1 and len(ms)==1:
                pairs=[(ts[0],ms[0])]
            else:
                tc=[]; mc=[]
                for t in ts:
                    ins=target_insns(t,sb,img)
                    tc.append(tokens(ins))
                for m in ms:
                    ins=mainline_insns(m,elf,text_mode)
                    if is_ftrace_call(ins): ins=ins[1:]
                    mc.append(tokens(ins))
                cand=[]
                for i,a in enumerate(tc):
                    for j,b in enumerate(mc):
                        if not a and not b: r=1.0
                        elif not a or not b: r=0.0
                        else: r=difflib.SequenceMatcher(None,a,b).ratio()
                        cand.append((r,i,j))
                cand.sort(key=lambda x:(-x[0],x[1],x[2]))
                ut=set(); um=set()
                for r,i,j in cand:
                    if i in ut or j in um: continue
                    ut.add(i); um.add(j); pairs.append((ts[i],ms[j]))
                for i,t in enumerate(ts):
                    if i not in ut: target_dups.append(t)
                for j,m in enumerate(ms):
                    if j not in um: mainline_dups.append(m)
            for t,m in pairs:
                paired+=1
                tt=target_insns(t,sb,img); mt=mainline_insns(m,elf,text_mode)
                tt,mt=normalize_pair(tt,mt)
                cat=classify(tt,mt)
                fn_key=(m['name'],m['shndx'],m['addr'])
                site_set=patch_by_key.get(fn_key,set())
                pts=set(patch_by_name.get(name,set()))|{t0[2] for t0 in site_set}
                if name.startswith('__SCT__'):
                    cat='runtime_static_call'
                    pts.add('static_call')
                cat2=cat
                if cat in ('diff_code','diff_operand') and site_set:
                    msame=patch_masked_same(tt,mt,t,m,site_set)
                    if msame is True: cat2='patch_only_diff'
                cat_counts[cat]+=1
                cat2_counts[cat2]+=1
                cat3=cat2
                if cat2 in ('diff_code','diff_operand') and reg_norm_same(tt,mt):
                    cat3='codegen_only_diff'
                cat3_counts[cat3]+=1
                pt_s=','.join(sorted(pts)) if pts else ''
                if pt_s: cat_patch['patched:'+cat]+=1
                else: cat_patch['no_patchsite:'+cat]+=1
                records.append((name,t['addr'],t['span'],m['addr'],m['size'],cat,cat2,cat3,t['type'],pt_s,''))
        else:
            if ts:
                if name in all_main_names: labels.extend(ts)
                else: target_only.extend(ts)
            if ms:
                mainline_only.extend(ms)
    for t in target_only:
        records.append((t['name'],t['addr'],t['span'],0,0,'target_only','target_only','target_only',t['type'],'',''))
    for m in mainline_only:
        records.append((m['name'],0,0,m['addr'],m['size'],'mainline_only','mainline_only','mainline_only','','',''))
    for t in labels:
        records.append((t['name'],t['addr'],t['span'],0,0,'label','label','label',t['type'],'',''))
    for t in target_dups:
        records.append((t['name'],t['addr'],t['span'],0,0,'target_duplicate','target_duplicate','target_duplicate',t['type'],'',''))
    for m in mainline_dups:
        records.append((m['name'],0,0,m['addr'],m['size'],'mainline_duplicate','mainline_duplicate','mainline_duplicate','','',''))
    tsv=os.path.join(args.out_dir,'function_compare.tsv')
    with open(tsv,'w') as f:
        f.write('name\tt_addr\tt_len\tm_addr\tm_len\tcategory\tcategory_masked\tcategory_codegen\tt_type\tpatchsites\tnote\n')
        for r in records:
            f.write('\t'.join(str(x) for x in r)+'\n')
    with open(os.path.join(args.out_dir,'target_only.txt'),'w') as f:
        for t in sorted(target_only,key=lambda e:e['addr']):
            f.write('%s\t%x\t%d\t%s\n'%(t['name'],t['addr'],t['span'],t['type']))
    with open(os.path.join(args.out_dir,'mainline_only.txt'),'w') as f:
        for m in sorted(mainline_only,key=lambda s:(s['addr'],s['name'])):
            f.write('%s\t%x\t%d\n'%(m['name'],m['addr'],m['size']))
    with open(os.path.join(args.out_dir,'labels.txt'),'w') as f:
        for t in sorted(labels,key=lambda e:e['addr']):
            f.write('%s\t%x\t%d\t%s\n'%(t['name'],t['addr'],t['span'],t['type']))
    for cat in ('diff_code','diff_operand','same_sem','same_asm','same_bytes','empty','runtime_static_call','patch_only_diff','codegen_only_diff'):
        with open(os.path.join(args.out_dir,cat+'.txt'),'w') as f:
            for r in records:
                if r[7]==cat: f.write('\t'.join(str(x) for x in r)+'\n')
    summary={'target_symbols':len(te),'target_unique_addrs':len(set(e['addr'] for e in te)),
             'mainline_symbols':len(m_entries),'mainline_mode':'addr' if text_mode else 'vmlinux.o',
             'paired':paired,'target_only':len(target_only),'mainline_only':len(mainline_only),
             'labels':len(labels),'target_duplicate':len(target_dups),'mainline_duplicate':len(mainline_dups),
             'category_counts':dict(cat_counts),'category_masked_counts':dict(cat2_counts),'category_codegen_counts':dict(cat3_counts),'patch_split':dict(cat_patch)}
    with open(os.path.join(args.out_dir,'summary.json'),'w') as f:
        json.dump(summary,f,indent=1,sort_keys=True)
    print(json.dumps(summary,indent=1,sort_keys=True))

if __name__=='__main__':
    main()
