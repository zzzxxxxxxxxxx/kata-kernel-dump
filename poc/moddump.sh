#!/bin/sh
# root 之下：用自造 .ko 把指定模块镜像拷到"文件映射"，进程被杀也不丢数据
# 用法: moddump.sh <模块名> <输出文件>
set -e
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
N=${1:-hpvs_030507}
OUT=${2:-logs/mod_$N.bin}
SRC=$(awk -v n="$N" '$1==n{print $6}' /proc/modules)
SIZE=$(awk -v n="$N" '$1==n{print $2}' /proc/modules)
[ -n "$SRC" ] || { echo "模块 $N 不存在"; exit 1; }
echo "模块=$N src=$SRC size=$SIZE dst=0x30000000"
python3 mkdump.py "$SRC" "$SIZE" 0x30000000 "$PWD/logs/d.ko"

python3 "$PWD/doload.py" "$PWD/logs/d.ko" "$OUT" "$SIZE"
