#!/bin/bash
POB=$1; lo=$2; hi=$3; rm -rf /tmp/sc; mkdir -p /tmp/sc; chunk=0
for ((b=lo;b<hi;b+=0x8000000)); do
  r=""; i=0
  for ((p=b;p<b+0x8000000;p+=0x200000)); do
    a=$((POB + p + 0x1000000)); r="$r,0x$(printf %x $a):1"; echo "$i $p" >> /tmp/sc/idx$chunk; i=$((i+1))
  done
  ALLUPD=$POB MODE=dump RANGES="${r#,}" OUTDIR=/tmp/sc/c$chunk timeout 60 /tmp/lpe2 >/dev/null 2>&1
  ok=$(ls /tmp/sc/c$chunk/range*.bin 2>/dev/null|wc -l); [ "$ok" != "64" ] && echo "chunk$chunk ok=$ok"
  chunk=$((chunk+1))
done
echo "scanned $chunk chunks"
for f in /tmp/sc/c*/range*.bin; do
  [ "$(xxd -p "$f" 2>/dev/null)" = "69" ] || continue
  c=$(basename $(dirname $f)); c=${c#c}; n=${f##*range}; n=$((10#${n%.bin}))
  p=$(awk -v k=$n '$1==k{print $2}' /tmp/sc/idx$c); echo "HIT phys=$p"
done
