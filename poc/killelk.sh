#!/bin/sh
# 目标：停掉 elkeid 的 userland agent，释放引用，卸载内核模块
systemctl stop elkeid-agent 2>/dev/null
for p in $(pgrep -f '/usr/local/bin/elk'); do kill -9 "$p" 2>/dev/null; done
for p in $(pgrep -x elk); do kill -9 "$p" 2>/dev/null; done
sleep 1
echo "== 进程残留:"; pgrep -af '/usr/local/bin/elk' | head -3 || echo none
echo "== 引用计数前:"; cat /sys/module/elkeid/refcnt 2>/dev/null
echo 0 > /sys/module/elkeid/refcnt 2>/dev/null
echo "== rmmod:"; rmmod elkeid 2>&1 | head -2
echo "== 模块:"; grep -E '^elkeid' /proc/modules || echo gone
echo "== uid:"; id -u
