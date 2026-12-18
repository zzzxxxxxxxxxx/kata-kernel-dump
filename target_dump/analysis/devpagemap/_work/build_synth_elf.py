#!/usr/bin/env python3
import json, os, struct, sys
ROOT='/home/zzx/projects/kata-kernel-dump'
BASE=0xffff87ff81000000
data=open(ROOT+'/target_dump/analysis/devpagemap/_work/direct_lazy_work.bin','rb').read()
assert len(data)==0x3400000
# known runtime VA symbols
special={
 0xffff87ff812dc810:'kfree',
 0xffff87ff81139c90:'complete',
 0xffff87ff81cfbbb0:'xa_destroy',
 0xffff87ff81cfc5a0:'xa_erase',
 0xffff87ff81cfcb80:'xa_store',
 0xffff87ff81cfca50:'__xa_store',
 0xffff87ff81cfc660:'xa_store_range',
 0xffff87ff81d0ec10:'mutex_lock',
 0xffff87ff81d0db90:'mutex_unlock',
 0xffff87ff81d0ff90:'percpu_down_write',
 0xffff87ff81148580:'percpu_up_write',
 0xffff87ff810e0750:'cpus_read_unlock',
 0xffff87ff81d0d510:'wait_for_completion',
 0xffff87ff81713d20:'percpu_ref_kill_and_confirm',
 0xffff87ff81d0ec10:'mutex_lock',
 0xffff87ff81360700:'get_dev_pagemap',
 0xffff87ff813608f0:'devmap_managed_enable_put',
 0xffff87ff81360910:'devmap_managed_enable_get',
 0xffff87ff81360930:'pgmap_array_delete',
 0xffff87ff81360960:'pgmap_array_has_entry',
 0xffff87ff81360980:'pgmap_array_insert',
 0xffff87ff813609d0:'pgmap_pfn_valid',
 0xffff87ff81360ac0:'vmem_altmap_offset',
 0xffff87ff81360ae0:'vmem_altmap_free',
 0xffff87ff81360af0:'free_zone_device_page',
 0xffff87ff8135fcc0:'f_35fcc0',
 0xffff87ff8135fcd0:'dev_pagemap_percpu_release',
 0xffff87ff8135fd40:'memunmap_pages',
 0xffff87ff8135ffe0:'devm_memremap_pages_release',
 0xffff87ff8135fff0:'memremap_pages',
 0xffff87ff81360600:'devm_memremap_pages',
 0xffff87ff81360660:'zone_device_page_init',
 0xffff87ff81360c10:'dev_pagemap_lazy_sysfs_release',
 0xffff87ff81360c20:'dev_pagemap_lazy_percpu_release',
 0xffff87ff81360c30:'dev_pagemap_lazy_stat_show',
 0xffff87ff81360cc0:'dev_pagemap_add_lazy_stats',
 0xffff87ff81360d80:'dev_pagemap_create_lazy',
 0xffff87ff813611f0:'dev_pagemap_ensure_lazy',
 0xffff87ff81361660:'dev_pagemap_release_lazy',
 0xffff87ff81873dc0:'pmem_lazy_release',
 0xffff87ff81873cf6:'__pmem_clear_poison',
 0xffff87ff81873d90:'pmem_pagemap_memory_failure',
 0xffff87ff81874f80:'pmem_dax_direct_access',
 0xffff87ff81873dd0:'nd_pmem_notify',
 0xffff87ff8131abf0:'mem_hotplug_begin',
 0xffff87ff8131ac10:'mem_hotplug_done',
 0xffff87ff8131b200:'mhp_range_allowed',
 0xffff87ff8131b190:'mhp_get_pluggable_range',
 0xffff87ff813357f0:'vendor_813357f0',
 0xffff87ff81335ac0:'vendor_81335ac0',
 0xffff87ff81335b40:'vendor_81335b40',
 0xffff87ff81335b60:'vendor_81335b60',
 0xffff87ff8107cbe0:'track_pfn_remap',
 0xffff87ff8107cd20:'untrack_pfn',
 0xffff87ff81072690:'vendor_81072690',
 0xffff87ff810726b0:'kernel_physical_mapping_remove',
 0xffff87ff81d08ff0:'remove_pfn_range_from_zone',
 0xffff87ff81d09280:'move_pfn_range_to_zone',
 0xffff87ff81d08b10:'memmap_init_zone_device',
 0xffff87ff81307ef0:'is_vmalloc_addr',
 0xffff87ff81077f20:'arch_invalidate_pmem',
 0xffff87ff818658e0:'nvdimm_clear_poison',
 0xffff87ff818787c0:'dax_holder_notify_failure',
 0xffff87ff81878440:'dax_get_private',
 0xffff87ff81874e70:'__pmem_direct_access',
 0xffff87ff818505a0:'vendor_818505a0',
}
syms=dict(special)
try:
    ks=json.load(open(ROOT+'/target_dump/analysis/fmmap/ksym_export.json'))
    for k,v in ks.items():
        a=int(k,0) if isinstance(k,str) else int(k)
        # ksym keys are link VAs; detect
        if a>=0xffffffff80000000:
            rv=(a-0x780000000000)&0xffffffffffffffff
        else: rv=a
        if BASE<=rv<BASE+len(data) and rv not in syms:
            nm=v if isinstance(v,str) else str(v)
            nm=''.join(ch if (ch.isalnum() or ch=='_') else '_' for ch in nm)
            if nm: syms[rv]=nm
except Exception as e:
    print('ksym load error',e,file=sys.stderr)
# Build ELF: two PT_LOAD segments .text [0,0x1000000) and .data [0x1000000,0x3400000)
TEXT_SIZE=0x1000000
segs=[('.text',BASE,0x0,TEXT_SIZE,5),('.data',BASE+TEXT_SIZE,TEXT_SIZE,0x2400000,6)]
ELFFOFF=0x1000
buf=bytearray(ELFFOFF+len(data))
buf[ELFFOFF:ELFFOFF+len(data)]=data
# symbols
strtab=bytearray(b'\0')
def addname(s):
    o=len(strtab); strtab.extend(s.encode()+b'\0'); return o
locals_l=[]; globals_l=[]
for addr,nm in sorted(syms.items()):
    off=addr-BASE
    if off<0 or off>=len(data): continue
    typ=2 if off<TEXT_SIZE else 1  # FUNC if in text else OBJECT
    st_info=(1<<4)|typ  # global
    no=addname(nm)
    globals_l.append((no,st_info,0,1,addr,0))
symtab=b'\0'*24 + b''.join(struct.pack('<IBBHQQ',*e) for e in globals_l)
nlocal=1
sh_info=nlocal
# file layout after data
cur=ELFFOFF+len(data)
cur=(cur+7)&~7
symoff=cur; cur+=len(symtab)
stroff=cur; cur+=len(strtab)
shstr=b'\0.text\0.data\0.symtab\0.strtab\0.shstrtab\0'
def shname(s): return shstr.index(b'\0'+s.encode()+b'\0')+1 if s else 0
shstroff=cur; cur+=len(shstr)
cur=(cur+7)&~7
shoff=cur
sh=[]
sh.append((0,0,0,0,0,0,0,0,0,0))
for nm,va,fo,sz,fl in segs:
    sh.append((shname(nm),1,6 if nm=='.data' else 6,va,ELFFOFF+fo,sz,0,0,0x1000,0))
# section flags: text alloc+exec+write=6 (SHF_WRITE=1? actually SHF_WRITE=1, ALLOC=2, EXEC=4)
sh.append((shname('.symtab'),2,0,0,symoff,len(symtab),3,sh_info,8,24))
sh.append((shname('.strtab'),3,0,0,stroff,len(strtab),0,0,1,0))
sh.append((shname('.shstrtab'),3,0,0,shstroff,len(shstr),0,0,1,0))
shnum=len(sh)
# fix section table after knowing offsets (rebuild with proper flags/links)
sh=[]
sh.append((0,0,0,0,0,0,0,0,0,0))
sh.append((shname('.text'),1,6,segs[0][1],ELFFOFF+0,segs[0][3],0,0,0x1000,0))
sh.append((shname('.data'),1,3,segs[1][1],ELFFOFF+segs[1][2],segs[1][3],0,0,0x1000,0))
sh.append((shname('.symtab'),2,0,0,symoff,len(symtab),4,sh_info,8,24))
sh.append((shname('.strtab'),3,0,0,stroff,len(strtab),0,0,1,0))
sh.append((shname('.shstrtab'),3,0,0,shstroff,len(shstr),0,0,1,0))
shnum=len(sh)
shoff=cur
total=shoff+64*shnum
buf.extend(b'\0'*(total-len(buf)))
buf[symoff:symoff+len(symtab)]=symtab
buf[stroff:stroff+len(strtab)]=strtab
buf[shstroff:shstroff+len(shstr)]=shstr
e_ident=b'\x7fELF'+bytes([2,1,1,0])+b'\0'*8
ehdr=struct.pack('<16sHHIQQQIHHHHHH',e_ident,2,62,1,BASE,64,shoff,0,64,56,2,64,shnum,shnum-1)
buf[:64]=ehdr
phoff=64
# text segment offsets file 0x1000 + 0, data 0x1000+0x1000000? NO: file layout data at ELFFOFF+0x1000000, good
for i,(nm,va,fo,sz,fl) in enumerate(segs):
    pf=5 if nm=='.text' else 6
    p=phoff+i*56
    ph=struct.pack('<IIQQQQQQ',1,pf,ELFFOFF+fo,va,va,sz,sz,0x1000)
    buf[p:p+56]=ph
p=shoff
for s in sh:
    buf[p:p+64]=struct.pack('<IIQQQQIIQQ',*s); p+=64
out=ROOT+'/target_dump/analysis/devpagemap/_work/lazy_synth.elf'
open(out,'wb').write(buf)
print('wrote',out,'size',len(buf),'syms',len(globals_l))