#!/usr/bin/env python3
import json,re,shutil,collections,os
ROOT='/home/zzx/projects/kata-kernel-dump'
HERE=ROOT+'/target_dump/analysis/hpvs'
PROXY_TEXT_VA=0xffffffffc0219000
M0307_TEXT_VA=0xffffffffc023e000

def split_blocks(txt):
    lines=txt.splitlines()
    hits=[]
    for i,l in enumerate(lines):
        m=re.search(r'fcn\.(ffffffff[0-9a-f]+)',l)
        if m: hits.append((i,int(m.group(1),16)))
    blocks=[]
    for n,(i,va) in enumerate(hits):
        start=i
        # include return type line directly above if this line only has fcn name or is signature continuation
        if i>0:
            prev=lines[i-1].strip()
            if prev and not prev.endswith('{') and not prev.endswith('}') and re.match(r'^[A-Za-z_][A-Za-z0-9_ *]*$',prev) and 'fcn.' not in prev:
                start=i-1
        end=hits[n+1][0] if n+1<len(hits) else len(lines)
        # trim blank lines
        while end>start and not lines[end-1].strip(): end-=1
        blocks.append((va,'\n'.join(lines[start:end])))
    return blocks

# ---------- proxy key functions ----------
ps=json.load(open(HERE+'/hpvs_proxy_syms_repaired.json'))
pname={}
for r in ps:
    if r[1]: pname.setdefault(r[1],[]).append(r[2])
proxy_text=open(HERE+'/hpvs_proxy_fixed2.text.bin','rb').read()
def pbody(entry):
    o=entry-PROXY_TEXT_VA
    return entry+6 if text_at(proxy_text,o)==b'\x0f\x1f\x44\x00\x00\x90' else entry
def text_at(t,o):
    return t[o:o+6] if 0<=o<=len(t)-6 else b''
pblocks=dict(split_blocks(open(HERE+'/hpvs_proxy_all_decompiled2.txt').read()))
# rizin prints proxy_exit by symbol name and omits upgrade_module from full dump; add manual blocks
ptxt=open(HERE+'/hpvs_proxy_all_decompiled2.txt').read()
idx=ptxt.find('void sym.proxy_exit')
if idx>=0: pblocks[0xffffffffc0223fe0]=ptxt[idx:].rstrip()
pblocks[0xffffffffc021a4e6]=open(HERE+'/extra_upgrade_module.txt').read().rstrip()
p_select=[
 ('set_upgrade_timeout_s','set_upgrade_timeout_s'),
 ('set_freeze_timeout_s','set_freeze_timeout_s'),
 ('upgrade_is_broken','upgrade_is_broken'),
 ('trigger_unload','trigger_unload'),
 ('trigger_freeze','trigger_freeze'),
 ('get_vsp_status','get_vsp_status'),
 ('register_vs_module','register_vs_module'),
 ('vsp_call_upgrade_stage','vsp_call_upgrade_stage'),
 ('vsp_call_upgrade_module','vsp_call_upgrade_module'),
 ('vsp_call_degrade_module','vsp_call_degrade_module'),
 ('vsp_replace_curr_module','vsp_replace_curr_module'),
 ('__vsp_wait_end','__vsp_wait_end'),
 ('vsm_begin_access','vsm_begin_access'),
 ('vsm_end_access','vsm_end_access'),
 ('upgrade_module','upgrade_module'),
 ('vs_v_bus_name','vs_v_bus_name'),
 ('vs_v_get_status','vs_v_get_status'),
 ('vs_f_read_iter','vs_f_read_iter'),
 ('vs_f_write_iter','vs_f_write_iter'),
 ('vs_i_lookup','vs_i_lookup'),
 ('vs_dma_map_page','vs_dma_map_page'),
 ('proxy_exit','proxy_exit'),
]
pout=['/* hpvs_proxy 3.5.7 key function decompilations (rz-ghidra, analysis ELF: stack_chk_fail call replaced by ud2).',
      ' * Module text VA 0xffffffffc0219000; body address = symbol+6 for ftrace NOP prologue entries. */','']
for disp,nm in p_select:
    ent=pname.get(nm,[None])[0]
    if ent is None:
        print('# proxy missing symbol',nm); continue
    b=pbody(ent)
    if b not in pblocks:
        print('# proxy missing block',nm,hex(ent),hex(b)); continue
    cout='/* === %s @ entry 0x%x body 0x%x size 0x%x === */'%(nm,ent,b,next((r[3] for r in ps if r[1]==nm),0))
    pout+= [cout,pblocks[b],'']
open(HERE+'/hpvs_proxy_key_functions.c','w').write('\n'.join(pout))
print('proxy key funcs written',sum(1 for x in pout if x.startswith('/* ===')))

# ---------- 030507 key functions ----------
sm=json.load(open(HERE+'/hpvs_030507_syms_repaired.json'))
by={}
for v in sm.values():
    if v.get('name'): by.setdefault(v['value'],[]).append(v)
name2va={}
for v in sm.values():
    if v.get('name'): name2va.setdefault(v['name'],[]).append(v['value'])
mtext=open(ROOT+'/target_dump/modules/extracted/hpvs_030507.text.bin','rb').read()
def mname_for(a):
    for va in (a-6,a):
        if va in by: return by[va][0]['name'],va
    return None,None
allblocks={}
for fn in ['key1.txt','key_iface.txt','key2.txt']:
    for a,blk in split_blocks(open(HERE+'/'+fn).read()):
        nm,ent=mname_for(a)
        allblocks[a]=(nm,blk,fn,ent)
# add manual extra blocks missing from key dumps
allblocks[0xffffffffc023f6f6]=('dstruct_stage2',open(HERE+'/extra_dstruct_stage2.txt').read().rstrip(),'extra',0xffffffffc023f6f0)
allblocks[0xffffffffc0259686]=('fuse_gvs_stage2',open(HERE+'/extra_fuse_gvs_stage2.txt').read().rstrip(),'extra',0xffffffffc0259680)
m_select=[
 'pfs_init','pfs_init_module','pfs_upgrade_stage','pfs_upgrade_module','pfs_degrade','pfs_upgrade',
 'pfs_gvs_upgrade','pfs_gvs_cleanup','pfs_gvs_stage2','pfs_stage2',
 'dstruct_init','__dstruct_init','__dstruct_cleanup','dstruct_stage2',
 'fuse_init','fuse_upgrade','fuse_degrade','fuse_gvs_init','fuse_gvs_cleanup','fuse_gvs_stage2',
 'fuse_conn_init','fuse_backend_init','fuse_do_ioctl','fuse_file_read_iter','fuse_file_write_iter',
 'fuse_gvs_init','fuse_gvs_cleanup',
 'ops_flags_ioctl','fuse_conn_congestion_threshold_read','fuse_conn_congestion_threshold_write',
 'icache_count_read','icache_scan_write','req_stats_write','stats_show','dbg_status_show',
 'vduse_init','vduse_ioctl','vduse_dev_ioctl','vduse_dev_write_iter','vduse_upgrade','vduse_degrade',
 'vduse_stage2','vduse_cleanup','virtio_fs_upgrade_start','virtio_fs_upgrade_end',
]
mout=['/* hpvs_030507 3.5.7 key function decompilations (rz-ghidra, analysis ELF: stack_chk_fail call replaced by ud2).',
      ' * Module text VA 0xffffffffc023e000. No code-byte repairs were required in hpvs_030507.text.',
      ' * Symbols were reconstructed from core_kallsyms with damaged st_value low bytes fixed; see REPORT.md. */','']
used=set()
for nm in m_select:
    if nm in used: continue
    used.add(nm)
    vas=name2va.get(nm,[])
    if not vas: print('# 030507 missing symbol',nm); continue
    found=False
    for va in vas:
        ent=va
        o=va-M0307_TEXT_VA
        b=va+6 if text_at(mtext,o)==b'\x0f\x1f\x44\x00\x00\x90' else va
        if b in allblocks:
            _,blk,fn,_=allblocks[b]
            v=next(v for v in sm.values() if v.get('name')==nm and v['value']==va)
            mout.append('/* === %s @ entry 0x%x body 0x%x size 0x%x (source %s) === */'%(nm,va,b,v.get('size',0),fn))
            mout.append(blk); mout.append(''); found=True
            break
    if not found: print('# 030507 missing block for',nm,[hex(x) for x in vas])
open(HERE+'/hpvs_030507_key_functions.c','w').write('\n'.join(mout))
print('030507 key funcs written',sum(1 for x in mout if x.startswith('/* ===')))

# ---------- canonical fixed text copy ----------
shutil.copyfile(HERE+'/hpvs_proxy_fixed2.text.bin',HERE+'/hpvs_proxy_fixed.text.bin')

# ---------- merged patch manifest ----------
entries=json.load(open(HERE+'/hpvs_proxy_patches.json'))['patches']
body=json.load(open(HERE+'/proxy_body_patches_stage2.json'))
allp=[]
for p in entries+body:
    q=dict(p); q['module']='hpvs_proxy'; q['offset']=hex(int(p['va'],16)-PROXY_TEXT_VA); allp.append(q)
manifest={
 'project':'hpvs (HPVS 3.5.7 kernel modules)',
 'target':'6.6.95.bck.4-rc6-amd64 GCC 12.2.0',
 'modules':{
   'hpvs_proxy':{
     'text_va':'0xffffffffc0219000','text_size':'0xc000',
     'patched_bytes':len(allp),
     'patches':allp,
     'note':'All 208 repairs are in-place single-byte 0x00 restorations (entry NOP 65 + function body 143). Data/rodata were not modified.'
   },
   'hpvs_030507':{
     'text_va':'0xffffffffc023e000','text_size':'0x38000',
     'patched_bytes':0,
     'patches':[],
     'note':'Linear/recursive audit of all 674 unique function bodies found no zeroed/impossible instruction bytes, no invalid RIP-relative targets, no bad calls/jumps, and no gaps. 0 code-byte repairs. Symbol table values/names were deeply corrupted and were reconstructed from core_kallsyms + 16-byte NOP-entry alignment + size/order checks (see hpvs_030507_syms_repaired.json).'
   }
 },
 'summary':{'total_code_byte_patches':len(allp),'hpvs_proxy':len(allp),'hpvs_030507':0}
}
json.dump(manifest,open(HERE+'/hpvs_patches.json','w'),indent=1,ensure_ascii=False)
with open(HERE+'/hpvs_proxy_patches_all.tsv','w') as f:
    f.write('module\tva\toffset\told\tnew\tconfidence\twhere\treason\n')
    for p in sorted(allp,key=lambda x:int(x['va'],16)):
        f.write('hpvs_proxy\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n'%(p['va'],p['offset'],p['old'],p['new'],p.get('confidence',''),p.get('where',''),p.get('reason','')))
with open(HERE+'/hpvs_030507_code_patches.tsv','w') as f:
    f.write('module\tva\toffset\told\tnew\tconfidence\twhere\treason\n# hpvs_030507.text: 0 code-byte patches (audit hpvs_030507_audit.json = [])\n')

# symbol repair TSV
raw=json.load(open(HERE+'/hpvs_030507_raw_entries.json'))
raw_by={r[0]:r for r in raw if r and r[0]}
with open(HERE+'/hpvs_030507_symbol_repairs.tsv','w') as f:
    f.write('idx\tname\traw_value\tfixed_value\tsize\tchanged_value\n')
    cnt=0
    for k,v in sorted(sm.items(),key=lambda kv:int(kv[0])):
        rv=v.get('raw_value',v['value'])
        if rv!=v['value']:
            cnt+=1
            f.write('%s\t%s\t0x%x\t0x%x\t0x%x\tvalue\n'%(k,v.get('name',''),rv,v['value'],v.get('size',0)))
print('symbol repair rows',cnt)
