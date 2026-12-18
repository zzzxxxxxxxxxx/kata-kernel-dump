#!/bin/bash
set -e
cd "$(dirname "$0")"
# usage: run.sh <env lines file> [timeout_sec]
ENVF=${1:-env.txt}
TMO=${2:-120}
gcc -O2 -static -w -o root/init init.c 2>/dev/null || true
cp "${EXE:-../poc/e61}" root/exploit
if [ -n "${KO:-}" ]; then cp "$KO" root/testmod.ko; else rm -f root/testmod.ko; fi
cp "$ENVF" root/env.txt
chmod +x root/init root/exploit
mkdir -p hostshare
(cd root && find . -print0 | cpio --null -o -H newc 2>/dev/null | gzip -1 > ../initrd.cpio.gz)
KERNEL=../build/linux-6.6.95/arch/x86/boot/bzImage
timeout "$TMO" qemu-system-x86_64 \
  -enable-kvm -cpu host -smp 2 -m "${QEMUMEM:-1024}" \
  -kernel "$KERNEL" -initrd initrd.cpio.gz \
  -append "console=ttyS0 nokaslr panic=-1 oops=panic ${KEXTRA:-mitigations=off cgroup.memory=nokmem}" \
  -virtfs local,path="$PWD/hostshare",mount_tag=host0,security_model=none \
  ${QEMU_EXTRA:-} \
  -nographic -no-reboot -monitor none 2>&1
echo "QEMU_RC=$?"
