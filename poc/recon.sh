#!/bin/sh
echo "== id =="; id
echo "== kallsyms 目标符号 =="
grep -E " (init_task|init_cred|sys_call_table)$" /proc/kallsyms
echo "== debugfs =="
mkdir -p /sys/kernel/debug 2>/dev/null
mount -t debugfs none /sys/kernel/debug 2>&1 | head -2
ls /sys/kernel/debug 2>/dev/null | head -6
echo "== slabinfo =="; head -3 /proc/slabinfo
echo "== vmalloc 任务栈条目 =="; grep -c alloc_thread_stack_node /proc/vmallocinfo
echo "== modules =="; cat /proc/modules | head -5
