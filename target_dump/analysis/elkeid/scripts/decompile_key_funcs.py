#!/usr/bin/env python3
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
COMP=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ART=os.path.join(COMP,'artifacts')
DEC=os.path.join(COMP,'decompiled')
ELF=os.path.join(ART,'elkeid_synth_fixed.elf')
SYMS={s['name']:s for s in json.load(open(os.path.join(ART,'symbols.json'))) if s['name']}
NAMES=['filter_ioctl_internal','filter_ioctl','filter_store','filter_exit',
'execve_exe_check','execve_argv_check','rule_check','rule_enum.constprop.0',
'image_md5_check','image_md5_enum','print_execve_allowlist','print_argv_allowlist',
'smith_is_trusted_agent','trace_read_pipe','trace_get_control','trace_set_control',
'trace_ioctl_pipe','trace_release_pipe','trace_is_empty','anti_rootkit_worker',
'find_hidden_module','anti_rootkit_exit','psad_ip4_check','psad_ip4_clear',
'psad_ip6_check','psad_ip6_clear','image_md5_clear','del_all_execve_exe_allowlist','del_all_execve_argv_allowlist','kprobes_exit','hlist_enum','hash_murmur_OAAT64']
os.makedirs(DEC,exist_ok=True)
def safe(n): return re.sub(r'[^A-Za-z0-9_.-]','_',n)
def run(name):
    s=SYMS[name]; va=s['value']; size=s['size']
    # Ghidra/rizin splits off entry alignment NOPs, so target the body after 6 bytes of NOP when present
    body=va+6 if name!='kprobes_exit' else va
    cmd=['rizin','-q','-e','scr.color=0','-c',f'aaa; s {body:#x}; pdg',ELF]
    try:
        p=subprocess.run(cmd,capture_output=True,timeout=300)
        out=p.stdout.decode('utf-8','replace')
        out=re.sub(r'\x1b\[[0-9;]*[A-Za-z]','',out)
        # strip leading control chars and blank-only output
        out=''.join(ch for ch in out if ch in '\n\r\t' or ord(ch)>=32)
        out=out.strip('\n')+'\n'
        ok='No function' not in out and len(out.strip())>20
    except subprocess.TimeoutExpired:
        out='// decompilation timeout\n'; ok=False
    header=(f'// elkeid module {name}\n// VA={va:#x} body={body:#x} size={size} (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)\n'
            f'// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).\n\n')
    path=os.path.join(DEC,safe(name)+'.c')
    open(path,'w').write(header+out)
    return (name,va,size,ok,len(out.splitlines()),(p.stderr.decode('utf-8','replace')[:200] if 'p' in dir() else ''))
with ThreadPoolExecutor(max_workers=6) as ex:
    res=list(ex.map(run,NAMES))
for r in res: print(r[0],hex(r[1]),r[2],'OK' if r[3] else 'FAIL',r[4],'lines',r[5].replace('\n',' '))
json.dump([{'name':r[0],'va':hex(r[1]),'size':r[2],'ok':r[3],'lines':r[4]} for r in res],open(os.path.join(DEC,'manifest.json'),'w'),indent=1)
