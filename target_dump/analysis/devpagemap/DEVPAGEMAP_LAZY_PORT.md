# dev_pagemap_lazy 主线 6.6.95 移植与测试

目标内核（`6.6.95.bck.4-rc6-amd64`）内建了 `dev_pagemap_lazy`：`virtio_pmem` 的 pmem 区域在启动时只建立直接映射和 `dev_pagemap` 骨架，访问到 2 MiB subsection 时才建立对应 vmemmap 与 `ZONE_DEVICE` 页。目录 [target_dump/analysis/devpagemap/REPORT.md](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/REPORT.md>) 记录了目标模块的分析与修复结果；本文件记录在本地主线 6.6.95 上复现该功能的移植与验证。对应的 QEMU 测试脚手架与内核构建目录已移除，以下保留测试过程记录。

## 补丁

- 补丁文件：[dev_pagemap_lazy_6.6.95.patch](</home/zzx/projects/kata-kernel-dump/dev_pagemap_lazy_6.6.95.patch>)，相对 vanilla Linux 6.6.95，共 8 个文件、530 insertions、5 deletions。
- 修改文件：
  - `include/linux/memremap.h`
  - `mm/memremap.c`
  - `arch/x86/include/asm/pgtable.h`
  - `arch/x86/mm/init_64.c`
  - `include/linux/libnvdimm.h`
  - `drivers/nvdimm/virtio_pmem.c`
  - `drivers/nvdimm/pmem.h`
  - `drivers/nvdimm/pmem.c`

## 实现要点

- 通过内核参数 `virtio_pmem.lazy_pagemap=1` 启用；`virtio_pmem_probe` 给 `nd_region` 设置 lazy flag，`pmem_attach_disk` 改走 `dev_pagemap_create_lazy()`。
- 以 2 MiB subsection 为单位延迟建立 vmemmap/`ZONE_DEVICE` 页：`dev_pagemap_ensure_lazy()` 在 DAX direct access 和 clear_poison 路径调用；卸载时 `dev_pagemap_release_lazy()` 回收已建立的 subsection。
- sysfs 统计：`/sys/kernel/lazy_pagemap/<disk>/{total_subsections,active_subsections,active_bytes,failures}`（只读 0444）。
- 修正目标原版 `active_bytes = active_subsections << 15` 的口径问题：每个 subsection 实际覆盖 2 MiB，移植版按 `active_subsections * 2MiB` 输出。
- 修复 `pmem` clear_poison 路径中重复调用 `nvdimm_clear_poison()` 的问题，改为 ensure 后只调用一次。

## 本地 QEMU KVM 测试

内核构建：

    cd build/linux-6.6.95
    make -j36 bzImage

测试环境：QEMU KVM、2 个 vCPU、1 GiB 初始 RAM（`maxmem=16G,slots=8`）、2 GiB `virtio-pmem` 设备、无 journal ext4 文件系统（`dax=always,rw`），文件系统中放置 64 MiB 的 `data.bin`。测试程序为 [qemu/pmem_test.c](</home/zzx/projects/kata-kernel-dump/qemu/pmem_test.c>)。

复现大致命令：

    mkdir -p qemu/fsroot
    dd if=/dev/urandom of=qemu/fsroot/data.bin bs=1M count=64
    truncate -s 2G qemu/pmem.img
    mkfs.ext4 -q -F -O ^has_journal -d qemu/fsroot qemu/pmem.img
    gcc -O2 -static -w -o qemu/pmem_test qemu/pmem_test.c

    cd qemu
    # baseline
    EXE=./pmem_test QEMUMEM=1024 \
      QEMU_EXTRA="-object memory-backend-file,id=mem1,share=on,mem-path=$PWD/pmem.img,size=2G -device virtio-pmem-pci,memdev=mem1,id=nv1" \
      ./run.sh env_pmem_baseline.txt 60

    # lazy
    KEXTRA="mitigations=off cgroup.memory=nokmem virtio_pmem.lazy_pagemap=1" \
      EXE=./pmem_test QEMUMEM=1024 \
      QEMU_EXTRA="-object memory-backend-file,id=mem1,share=on,mem-path=$PWD/pmem.img,size=2G -device virtio-pmem-pci,memdev=mem1,id=nv1" \
      ./run.sh env_pmem_lazy.txt 60

测试输出保存在 [pmem_test_baseline.txt](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/artifacts/pmem_test_baseline.txt>)、[pmem_test_lazy.txt](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/artifacts/pmem_test_lazy.txt>)、[pmem_test_lazy_unbind.txt](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/artifacts/pmem_test_lazy_unbind.txt>)。

结果摘要：

| 指标 | baseline | lazy |
|---|---:|---:|
| 启动后 MemFree | 937712 kB | 969432 kB |
| 节省 | — | 约 31.9 MiB（2 GiB pmem 理论 vmemmap 32 MiB） |
| total_subsections | — | 1024 |
| 启动时 active_subsections | — | 0 |
| 读取 64 MiB + mmap 后 active_subsections | — | 33 |
| 读取后 active_bytes | — | 69206016（33 × 2 MiB） |
| failures | — | 0 |

另外验证了写入 1 MiB 并读回、mmap 读取、卸载后 sysfs unbind，均成功且无 panic/WARN；unbind 后统计节点消失。

## 目标沙箱收益估算

目标环境内存 4,129,432 kB，pmem0 894 MiB / namespace 896 MiB，struct page 64 B，2 MiB subsection：

- vmemmap 总量 = pmem_size / 4096 × 64 = pmem_size / 64。
- 每个 subsection 的 vmemmap = 512 × 64 = 32 KiB。
- 894 MiB -> 447 subsections -> 13.97 MiB；896 MiB -> 448 subsections -> 14.0 MiB。
- 实际节省 = (total_subsections - active_subsections) × 32 KiB；全部 subsection 激活时收益为 0。

因此在目标约 132 MiB MemFree 的情况下，启动期上限约增加 14 MiB（约 +10.6% MemFree，占总内存约 0.35%）；若容量放大（64 GiB -> 1 GiB vmemmap，1 TiB -> 16 GiB vmemmap）收益线性增加。代价是首次访问 subsection 的建立延迟，以及全部区域最终被访问时收益归零。
