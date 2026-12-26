#!/bin/sh
echo "== kallsyms 行数/样例 =="
wc -l < /proc/kallsyms
head -2 /proc/kallsyms
grep -m3 -E "init_task|sys_call_table|init_cred" /proc/kallsyms
echo "== kptr/perf 设置 =="
cat /proc/sys/kernel/kptr_restrict /proc/sys/kernel/perf_event_paranoid
echo "== kprobe 注册测试 =="
T=/sys/kernel/debug/tracing
[ -d $T ] || T=/sys/kernel/tracing
echo "tracing dir: $T"
echo 'p:mytest nft_do_chain' > $T/kprobe_events 2>&1 && echo "kprobe: OK" || echo "kprobe: FAIL"
grep -c . $T/kprobe_events 2>/dev/null
echo 'r:mytest2 nft_do_chain' >> $T/kprobe_events 2>&1 && echo "kretprobe: OK" || echo "kretprobe: FAIL"
echo "== vmallocinfo 样例 =="
head -2 /proc/vmallocinfo
grep -c "thread_stack\|alloc_thread_stack" /proc/vmallocinfo
echo "== slab 活跃 =="
head -3 /proc/slabinfo | tail -1
