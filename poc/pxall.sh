#!/bin/sh
cd /home/user/Doubao/chats/38460098737462530/kata-kernel-dump/poc || exit 1
O=logs/px_syms_$(cut -d. -f1 /proc/uptime).txt
awk '$1=="hpvs_proxy"{print "BASE="$6}' /proc/modules
grep -E "\[hpvs_proxy\]$" /proc/kallsyms > $O
echo "wrote $O lines=$(wc -l < $O)"
awk '$1=="hpvs_030507"{print "BASE507="$6}' /proc/modules
