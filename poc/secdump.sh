#!/bin/sh
# root 之下：按节地址排序算出连续映射区间，一次模块加载把整块模块都拷出来
# 用法: secdump.sh <模块名> <输出文件>
set -e
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
N=${1:-hpvs_030507}
OUT=${2:-logs/sec_$N.bin}
D=/sys/module/$N/sections
[ -d "$D" ] || { echo "无 $D"; exit 1; }

python3 - "$N" "$D" <<'PY' > /tmp/ranges.txt
import os, sys
n, d = sys.argv[1], sys.argv[2]
secs = []
for f in os.listdir(d):
    try: a = int(open(os.path.join(d, f)).read().strip(), 16)
    except Exception: continue
    secs.append((a, f))
secs.sort()
base = int(open("/proc/modules").read().split("%s " % n)[1].split()[4], 16) if False else None
for i, (a, f) in enumerate(secs):
    nxt = secs[i+1][0] if i+1 < len(secs) else a + 0x1000
    ln = min(nxt - a, 0x200000)
    if ln <= 0: continue
    print("%#x %d %s" % (a, ln, f))
PY
wc -l < /tmp/ranges.txt | xargs echo "区间数:"
awk '{print $1, $2}' /tmp/ranges.txt | python3 mkdump2.py /tmp/sd.ko
python3 doload.py /tmp/sd.ko "$OUT" $(python3 - <<'PY'
s = 0
for l in open("/tmp/ranges.txt"):
    p = l.split()
    if len(p) >= 2: s += (int(p[1]) + 0xFFF) & ~0xFFF
print(s)
PY
)
