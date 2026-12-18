#!/usr/bin/env python3
import subprocess,re,os
B=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(B)
ART=os.path.join(COMP,'artifacts')
DEC=os.path.join(COMP,'decompiled')
mods={
'fmmap':('fmmap_fixed_synth.elf','fmmap_fixed_decomp.c','fmmap_fixed_disasm.txt',[('fmmap_reg_ops',0xffffffffc0201000,'text'),('find_tg_by_mmid',0xffffffffc0201020,'text'),('fmmap_may_split',0xffffffffc02010c0,'text'),('vmm_default_unreg',0xffffffffc02010d0,'text'),('vmm_default_reg',0xffffffffc02010f0,'text'),('fmmap_find_special_page',0xffffffffc0201140,'text'),('find_or_create_self_tg',0xffffffffc0201190,'text'),('fmmap_open',0xffffffffc0201220,'text'),('fmmap_apply_pte',0xffffffffc02013f0,'text'),('fmmap_register_node',0xffffffffc02014c0,'text'),('put_reg_node_pages',0xffffffffc0201c20,'text'),('fmmap_remap_node',0xffffffffc0201ce0,'text'),('fmmap_tg_cleanup_mapper',0xffffffffc0202100,'text'),('fmmap_tg_cleanup_reg',0xffffffffc0202280,'text'),('fmmap_mmu_invalidate_range_start',0xffffffffc0202350,'text'),('fmmap_unregister_node',0xffffffffc0202430,'text'),('fmmap_unmap_node',0xffffffffc0202510,'text'),('fmmap_ioctl',0xffffffffc02027d0,'text'),('fmmap_do_release',0xffffffffc0202900,'text'),('fmmap_release',0xffffffffc02029e0,'text'),('fmmap_exit',0xffffffffc0202a20,'text')]),
'virtio_fmmap':('virtio_fmmap_fixed_synth.elf','virtio_fmmap_fixed_decomp.c','virtio_fmmap_fixed_disasm.txt',[('virtio_fmmap_remove',0xffffffffc020f000,'text'),('fmmap_notify',0xffffffffc020f040,'text'),('virtio_fmmap_probe',0xffffffffc020f070,'text'),('fmmap_vq_send_action',0xffffffffc020f170,'text'),('virtio_fmmap_reg',0xffffffffc020f540,'text'),('virtio_fmmap_unreg',0xffffffffc020f5b0,'text'),('virtio_fmmap_driver_exit',0xffffffffc020f610,'text')])}
for mod,(elf,out,disout,funcs) in mods.items():
    text=open(os.path.join(ART,'fixed',mod+'.text.bin'),'rb').read()
    base=int(re.search(r'([0-9a-f]{8,})\.text',elf).group(1),16) if False else (0xffffffffc0201000 if mod=='fmmap' else 0xffffffffc020f000)
    bodies=[]
    for name,va,sec in funcs:
        off=va-base
        body=va+6 if text[off:off+6]==b'\x0f\x1f\x44\x00\x00\x90' else va
        bodies.append((name,va,body))
    cmds=['aaa']
    for name,va,body in bodies:
        cmds += [f's {hex(body)}; af', f'?e \\n=== {name} ({hex(va)}) body={hex(body)} ===\\n', 'pdg', '?e \\n--- disasm ---\\n', f's {hex(body)}; pdf']
    elf_path=os.path.join(ART,elf)
    p=subprocess.run(['rizin','-q','-e','scr.color=0','-c','; '.join(cmds),elf_path],capture_output=True,text=True,timeout=300)
    txt=p.stdout.replace('\x1b[2K','')
    # split into decomp and disasm sections
    open(os.path.join(DEC,out),'w').write(txt)
    p2=subprocess.run(['rizin','-q','-e','scr.color=0','-c','aaa; '+ '; '.join(f'?e === {n} {hex(v)} ===; s {hex(b)}; af; pdf' for n,v,b in bodies), elf_path],capture_output=True,text=True,timeout=300)
    open(os.path.join(DEC,disout),'w').write(p2.stdout.replace('\x1b[2K',''))
    print(mod, 'decomp bytes', len(txt), 'stderr', p.stderr[:200], 'disasm bytes', len(p2.stdout))
