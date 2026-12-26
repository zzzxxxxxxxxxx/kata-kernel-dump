#!/bin/sh
# root: 用 kprobe 读取模块内存片段（容错），输出十六进制
N=${1:-hpvs_030507}; OFF=${2:-0}; NQ=${3:-16}
T=/sys/kernel/debug/tracing
mount -t debugfs none /sys/kernel/debug 2>/dev/null
B=$(awk -v n="$N" '$1==n{print $6}' /proc/modules)
A=$(python3 -c "print(hex(int('$B',16)+$OFF))")
ARGS=$(python3 -c "
a=int('$A',16)
print(' '.join('a%d=@%#x:x64'%(i,a+8*i) for i in range($NQ)))")
echo > $T/kprobe_events
echo "p:kb __x64_sys_getpid $ARGS" > $T/kprobe_events || { cat $T/error_log 2>/dev/null; exit 1; }
echo 1 > $T/events/kprobes/kb/enable
for i in 1 2 3; do :; done
python3 -c "import os;os.getpid()"
echo 0 > $T/events/kprobes/kb/enable
grep -a "kb:" $T/trace | tail -1
echo > $T/kprobe_events
