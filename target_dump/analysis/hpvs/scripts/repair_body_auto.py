import json, struct, os
from x86util import disasm
HERE=os.path.dirname(os.path.abspath(__file__))
COMP=os.path.dirname(HERE)
ART=os.path.join(COMP,'artifacts')
BASE=0xffffffffc0219000
END=BASE+len(open(os.path.join(ART,'hpvs_proxy_fixed.text.bin'),'rb').read())
t=bytearray(open(os.path.join(ART,'hpvs_proxy_fixed.text.bin'),'rb').read())
syms=json.load(open(os.path.join(ART,'hpvs_proxy_syms_repaired.json')))
patches=[]
# manual known patches: (va, newbyte, reason, confidence, func)
manual=[
 (0xffffffffc0219d92,0x75,'jne back to test eax loop after lock cmpxchg','high','trigger_freeze'),
 (0xffffffffc021cab6,0x48,'REX.W mov rdx,[rdx+0xc8] followed by test rdx,rdx','high','vs_dma_free_pages'),
 (0xffffffffc021cc6d,0x48,'test rdx,rdx after mov rdx,[rdx+0xc8] (REX.W zeroed)','high','vs_dma_free'),
 (0xffffffffc021cd46,0x48,'test rdx,rdx after mov rdx,[rax+0xc8] (REX.W zeroed)','high','vs_dma_alloc'),
 (0xffffffffc0223fe8,0x53,'push rbx prologue before lea rbx,[rip+..]','high','proxy_exit'),
 (0xffffffffc021b68b,0x44,'REX.R mov r13d,[rax+0xa8] (begin_access ctx id)','high','vs_v_find_vqs'),
 (0xffffffffc021c230,0x44,'REX.R mov r14d,[rdx+0xf8] (begin_access ctx id / restore)','high','vs_dma_unmap_resource'),
 (0xffffffffc021c580,0x44,'REX.R mov r14d,[rdx+0xdc]','high','vs_dma_unmap_page'),
 (0xffffffffc021c735,0x44,'REX.R mov r14d,[rax+0xe8]','high','vs_dma_get_sgtable'),
 (0xffffffffc021c9b1,0x44,'REX.R mov r14d,[rax+0x128]','high','vs_dma_alloc_noncontiguous'),
 (0xffffffffc021c9de,0x48,'REX.W mov rdx,[rax+0xc8] then test rdx','high','vs_dma_alloc_noncontiguous'),
 (0xffffffffc0219164,0x53,'push rbx (prologue/epilogue pairing)','high','trigger_unload'),
 (0xffffffffc0219199,0x85,'test eax,eax before jg after atomic read','high','trigger_unload'),
 (0xffffffffc02191d1,0x4c,'REX.WR prefix for mov r13,[rip+...]','high','trigger_unload'),
 (0xffffffffc02191ef,0x83,'sub esi,1 (retry loop)','high','trigger_unload'),
 (0xffffffffc021924e,0x48,'mov rdi,rbp before module_put','high','trigger_unload'),
 (0xffffffffc0219957,0x48,'add rax,[rdx+rdi*8] index qword array','high','vsp_none_count_inc'),
 (0xffffffffc0219d1e,0x89,'mov ecx,ebx variadic arg to snprintf','high','trigger_freeze'),
 (0xffffffffc021a3ed,0xf0,'lock prefix of lock add [rsp-4],0 smp_mb barrier','high','vsp_set_no_unload'),
 (0xffffffffc021a35d,0x85,'test ecx,ecx after lock dec (tentative)','medium','vsp_resume_send'),
 (0xffffffffc021a7ff,0x89,'mov edi,ebp logging arg','high','vsm_begin_access'),
 (0xffffffffc021af7a,0x48,'REX.W mov rax,[rax+0x2f0] vtable/device ptr','high','vs_v_enable_vq_after_reset'),
 (0xffffffffc021b059,0x48,'REX.W mov rax,[rax+0x88]','high','vs_v_disable_vq_and_reset'),
 (0xffffffffc021b25f,0x48,'REX.W mov rax,[rax+0x2f0]','high','vs_v_set_vq_affinity'),
 (0xffffffffc021b31f,0x44,'REX.R mov r12d,[rax+0xb8]','high','vs_v_bus_name'),
 (0xffffffffc021c912,0x48,'REX.W mov rax,[rax+0xc8] then test rax','high','vs_dma_free_noncontiguous'),
 (0xffffffffc021ca90,0x44,'REX.R mov r14d,[rdx+0x124] ctx id','high','vs_dma_free_pages'),
 (0xffffffffc021d1da,0x8b,'mov ebp,[rax+0x58]','high','vs_fs_type_kill_sb'),
 (0xffffffffc021d3c9,0x8b,'mov ebp,[rax+0x4c]','high','vs_fsc_reconfigure'),
 (0xffffffffc021d50e,0x44,'REX.R mov r12d,[rax+0x44]','high','vs_fsc_parse_monolithic'),
 (0xffffffffc021d66e,0x44,'REX.R mov r12d,[rax+0x3c]','high','vs_fsc_dup'),
 (0xffffffffc021d9cf,0x48,'REX.W mov rax,[rax+0x30] then r12d=[rax+0x10c]','high','vs_sb_show_stats'),
 (0xffffffffc021db4f,0x48,'REX.W mov rax,[rax+0x30]','high','vs_sb_show_devname'),
 (0xffffffffc021ef5e,0x48,'REX.W mov rax,[rax+0x30] first of two-level deref','high','vs_i_getattr'),
 (0xffffffffc021f64c,0x44,'REX.R mov r14d,[rdx+0x11c] ctx id','high','vs_i_create'),
 (0xffffffffc021f8a6,0x48,'REX.W lea rsi,[rsp+4]','high','vs_i_permission'),
 (0xffffffffc021fa16,0x44,'REX.R mov r14d,[rax+0x108] ctx id','high','vs_i_lookup'),
 (0xffffffffc021fd3e,0x48,'REX.W mov rax,[rax+0x60] then r12d=[rax+0xb4]','high','vs_d_manage'),
 (0xffffffffc02204cd,0x0f,'cmovne ebx,eax','high','vs_d_revalidate'),
 (0xffffffffc0220b0b,0x44,'REX.R mov r14d,[rax+0x16c] ctx id','high','vs_f_setlease'),
 (0xffffffffc0220d61,0x44,'REX.R mov r14d,[rax+0x164] ctx id','high','vs_f_splice_write'),
 (0xffffffffc0220e36,0x44,'REX.R mov r13d,[rax+0x160] ctx id','high','vs_f_flock'),
 (0xffffffffc0220fd6,0x44,'REX.R mov r13d,[rax+0x154] ctx id','high','vs_f_lock'),
 (0xffffffffc0221222,0x44,'REX.R mov r12d,[rax+0x148] ctx id','high','vs_f_release'),
 (0xffffffffc02216a2,0x44,'REX.R mov r12d,[rax+0x130] ctx id','high','vs_f_poll'),
 (0xffffffffc0221a7c,0x44,'REX.R mov r14d,[rax+0x118] ctx id','high','vs_f_write'),
 (0xffffffffc0221cd5,0x48,'REX.W mov rax,[rax+0x68]','high','vs_a_swap_rw'),
 (0xffffffffc0221e57,0x48,'REX.W mov rax,[rax+0x68]','high','vs_a_swap_activate'),
 (0xffffffffc0221f1f,0x44,'REX.R mov r12d,[rax+0xf0] ctx id','high','vs_a_error_remove_page'),
 (0xffffffffc0222096,0x48,'REX.W mov rax,[rax+0x68]','high','vs_a_is_partially_uptodate'),
 (0xffffffffc022215a,0x48,'REX.W mov rax,[rax+0x68]','high','vs_a_launder_folio'),
 (0xffffffffc022282a,0x48,'REX.W mov rax,[rax+0x68]','high','vs_a_readahead'),
 (0xffffffffc0222a32,0x48,'REX.W mov rax,[rax+0x68]','high','vs_a_read_folio'),
 (0xffffffffc0222ebc,0x48,'REX.W mov rax,[rax+0x48]','high','vs_e_get_parent'),
 (0xffffffffc02230fa,0x44,'REX.R mov r14d,[rax+0x5c]','high','vs_e_fh_to_dentry'),
 (0xffffffffc02231b9,0x48,'REX.W mov rax,[rax+0x48]','high','vs_e_encode_fh'),
 (0xffffffffc02233ef,0x44,'REX.R mov r12d,[rax+0xb8] ctx id','high','vs_vm_set_policy'),
 (0xffffffffc0223833,0x48,'REX.W mov rax,[rax+0x78]','high','vs_vm_map_pages'),
 (0xffffffffc0223999,0x48,'REX.W mov rax,[rax+0x78] (note listing said 3991 prev, map)','high','vs_vm_fault'),
]
for va,v,why,conf,nm in manual:
 o=va-BASE
 if o<0 or o>=len(t): continue
 if t[o]!=v:
  patches.append((va,t[o],v,why,conf,nm)); t[o]=v
funcs=[]
for _,nm,va,sz,info,sh,orig in syms:
 if nm and sz>0 and BASE<=va<BASE+len(t): funcs.append((va,sz,nm))
funcs.sort()
def body_of(va):
 o=va-BASE
 if t[o:o+5]==b'\x0f\x1f\x44\x00\x00' and o+5<len(t) and t[o+5]==0x90: return va+6
 return va
def plausible_target(tgt):
 return 0xffffffff81000000 <= tgt < 0xffffffffc0300000
unmatched=[]
for va,sz,nm in funcs:
 for _ in range(300):
  body=body_of(va); end=va+sz
  ins=disasm(bytes(t[body-BASE:end-BASE]),body)
  # Capstone drops an incomplete instruction at the tail; repair known zeroed tails first
  if ins:
   cov_end=ins[-1]['addr']+len(ins[-1]['bytes'])
   tail=bytes(t[cov_end-BASE:end-BASE])
   if tail and tail[0]==0:
    new=None; why=''
    if len(tail)==1:
     new=0xc3; why='trailing zeroed ret opcode (c3) after function body'
    elif len(tail)==5:
     rel=struct.unpack('<i',tail[1:5])[0]
     tgt=(cov_end+5+rel)&0xffffffffffffffff
     if plausible_target(tgt):
      new=0xe8; why='trailing zeroed call rel32 target %#x'%tgt
    if new is not None:
     o=cov_end-BASE
     patches.append((cov_end,0,new,why,'high',nm)); t[o]=new
     continue
  first=None
  for i,x in enumerate(ins):
   if x['bytes'][0]==0:
    first=(i,x); break
  if not first: break
  i,x=first; o=x['addr']-BASE; b=t[o:o+16]
  new=None; why=''; conf='high'
  if b[1:3]==b'\x44\x24' and b[4:8]==b'\x00\x00\x00\x00' and b[3]<0x80:
   new=0xc7; why='mov dword [rsp+off],0 (c7 opcode zeroed)'
  elif b[1]==0x44 and b[2]==0x8b:
   new=0x65; why='GS segment prefix 65 zeroed before mov rXd, gs:[rip+..]'
  elif b[1]==0x85 and b[2]==0xc0:
   new=0x48; why='REX.W 48 zeroed before test rax,rax'
  elif b[1]==0xc0:
   new=0x85; why='test eax,eax (85 zeroed)'
  elif b[1]==0xa8:
   new=0x8b; why='mov ebp,[rax+disp32] (8b opcode zeroed)'
  elif b[1]==0x68:
   new=0x8b; why='mov ebp,[rax+disp8] (8b opcode zeroed)'
  elif b[1]==0x83 and b[2:6]==b'\x44\x24\xfc\x00':
   new=0xf0; why='lock prefix of lock add [rsp-4],0 smp_mb barrier'
  elif b[1]==0x89 and b[2] in (0xee,0xde):
   new=0x48; why='REX.W mov rsi,rbp/rbx'
  elif b[1]==0x8d and b[2:6]==b'\x74\x24\x04':
   new=0x48; why='REX.W lea rsi,[rsp+4]'
  elif b[1]==0x45 and b[2]==0xd8:
   new=0x0f; why='cmovne ebx,eax (0f opcode zeroed)'
  elif b[1]==0x03 and b[2:5]==b'\x04\xfa':
   new=0x48; why='add rax,[rdx+rdi*8] (REX.W zeroed)'
  elif b[1]==0x03 and b[2:5]==b'\x00\x00\x00' and b[5]==0xe9:
   new=0xbe; why='mov esi,3 (be opcode zeroed) for __wake_up(wq,TASK_NORMAL,0,NULL)'
  elif b[1]==0x0d and plausible_target((x['addr']+6+struct.unpack('<i',bytes(b[2:6]))[0])&0xffffffffffffffff):
   new=0x8b; why='mov ecx,[rip+disp] (8b opcode zeroed)'
  else:
   rel=struct.unpack('<i',bytes(b[1:5]))[0]
   tgt=(x['addr']+5+rel)&0xffffffffffffffff
   if plausible_target(tgt):
    # avoid matching known c7/test etc handled above
    new=0xe8; why='call rel32 target %#x (e8 opcode zeroed)'%tgt
   else:
    unmatched.append((nm,hex(x['addr']),b[:12].hex(' '),hex(ins[i-1]['addr']) if i else '-',ins[i-1]['mnemonic']+' '+ins[i-1]['op_str'] if i else ''))
    break
  if new is not None:
   patches.append((x['addr'],0,new,why,conf,nm)); t[o]=new
open(os.path.join(ART,'hpvs_proxy_fixed2.text.bin'),'wb').write(t)
json.dump([{'va':hex(p[0]),'old':hex(p[1]),'new':hex(p[2]),'reason':p[3],'confidence':p[4],'where':p[5]} for p in patches],open(os.path.join(ART,'proxy_body_patches_stage2.json'),'w'),indent=1)
print('patches',len(patches),'unmatched funcs',len(unmatched))
for u in unmatched: print(u)
