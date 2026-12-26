#!/bin/sh
# root: 逐页可靠拷模块镜像
set -e
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
N=${1:-hpvs_030507}; OUT=${2:-logs/px_$N.bin}; MAXPG=${3:-200}
SRC=$(awk -v n="$N" '$1==n{print $6}' /proc/modules)
SIZE=$(awk -v n="$N" '$1==n{print $2}' /proc/modules)
g(){ grep -w "$1" /proc/kallsyms | awk '$2=="T"||$2=="t"{print $1; exit}'; }
KM=$(g kmalloc); CF=$(g copy_from_kernel_nofault); CU=$(g copy_to_user)
[ -n "$CU" ] || CU=$(g _copy_to_user)
[ -n "$SRC" ] && [ -n "$KM" ] && [ -n "$CF" ] && [ -n "$CU" ] || { echo "缺符号 src=$SRC km=$KM cf=$CF cu=$CU"; exit 1; }
PG=$(( (SIZE + 4095) / 4096 )); [ "$PG" -gt "$MAXPG" ] && PG=$MAXPG
echo "模块=$N src=$SRC size=$SIZE pages=$PG"
echo "符号 kmalloc=$KM cfkn=$CF ctou=$CU"
python3 mkdump4.py "$SRC" "$PG" 0x30000000 "0x$KM" "0x$CF" "0x$CU" "$PWD/logs/px.ko"
python3 doload.py "$PWD/logs/px.ko" "$OUT" "$((PG*4096))"
