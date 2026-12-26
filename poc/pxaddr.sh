#!/bin/sh
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
B=$(awk '$1=="hpvs_proxy"{print $6}' /proc/modules)
echo "base=$B"
python3 - "$B" <<'PY'
import sys,subprocess
base=int(sys.argv[1],16)
names="vs_i_permission vs_i_set_acl vs_kt_get_ownership vs_kt_namespace vs_vm_fault vs_dma_map_page vsm_begin_access vsm_end_access vs_file_permission vs_inode_permission".split()
want=set(names)
for line in open('/proc/kallsyms'):
    p=line.split()
    if len(p)>=3 and p[2] in want:
        a=int(p[0],16)
        print(f"{p[2]:24s} {a:#x}  off={a-base:#x}  type={p[1]}")
PY
