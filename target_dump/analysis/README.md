# 目标内核厂商组件分析报告索引

分析对象：`6.6.95.bck.4-rc6-amd64`（GCC 12.2.0，ByteDance STE-Kernel）内建/外挂组件。原始 dump 未修改，所有修复产物、符号恢复、合成 ELF 与反编译均在各子目录中。

## 输入数据版本

| 文件 | 大小 | sha256（前 12 位） | 状态 |
|---|---|---|---|
| `target_dump/kimage.full.bin` | 38,579,200 B（`0x24CAC00`） | `e26367b3bf3b` | **当前唯一镜像输入**，偏移 0 = `_text`，字节覆盖 98.0%、功能覆盖 100% |
| `target_dump/direct.bin` | 54,525,952 B（`0x3400000`） | `ae315e91656b` | **已删除**：`.rodata/.data/.bss` 实为未读取的 `0xcc` 填充，仅 `.text` 可用 |
| 更早的破损副本 | 同上 | `542a2237…`（修复后）、`6cbdf830…`（两次重复 dump，同一样本） | 仅作为历史记录留在各 REPORT 的补丁溯源里 |
| `target_dump/btf_sysfs.bin` | 5,749,752 B | `72854f4a819e` | 干净 BTF，未变 |

两份镜像的**文件偏移可以直接互换**（偏移 0 都是 `_text`），所以本文档和子报告里按偏移/VA 记录的结论不需要重算；早期报告里引用 `direct.bin` 的 sha256 属于历史输入，产物本身已在 `extracted/`、`artifacts/` 中固定。

## 组件来源

- **Elkeid**：确认是开源 ByteDance Elkeid（`bytedance/Elkeid` / `pandaychen/elkeid_fork` v1.9.1.9 fork）的定制版，有目标定制点（`trace_instance` 0x90 字节、`'O'` 调试分支、`CAP_SYS_MODULE` + comm 白名单、KMP next 表、版本串字面量 `LKM_VERSION`）。
- **HPVS**：未发现公开项目；源码路径指向 ByteDance 内部 `bytevs/HPVS`，底层含 Linux FUSE/vduse/vringh/virtio_ring 移植代码，但 HPVS 主体与热升级 proxy 无公开来源。此前“华为 HPVS”无字符串依据，已更正。
- **fmmap / virtio_fmmap**：未发现公开来源，倾向内部自研；仅使用 Linux 标准 GUP/mmu_notifier/`_PAGE_SPECIAL`/virtio 接口。
- **dev_pagemap_lazy**：主线 Linux 6.6.95 上的内部扩展补丁，未发现公开来源；StratoVirt 的主机侧 lazy rootfs 仅为相似思路，不是同源实现。

## 报告入口

| 组件 | 详细报告 | 修复副本 / 合成 ELF | 补丁清单 | 关键反编译 |
|---|---|---|---|---|
| Elkeid EDR（`elkeid.ko`） | [elkeid/REPORT.md](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/elkeid/REPORT.md>) | `artifacts/elkeid_text_patched.bin`、`artifacts/elkeid_synth_fixed.elf` | `artifacts/patch_list.json` / `artifacts/patch_list.csv`（663 条） | `decompiled/`（32 个函数） |
| HPVS（`hpvs_030507` + `hpvs_proxy`） | [hpvs/REPORT.md](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/hpvs/REPORT.md>) | `artifacts/hpvs_proxy_fixed2.text.bin`、`artifacts/hpvs_proxy_synth.elf`、`artifacts/hpvs_030507_synth.elf` | `artifacts/hpvs_patches.json`、`artifacts/hpvs_proxy_patches_all.tsv`（proxy 208 条；030507 代码 0 条，符号修复 242 条） | `decompiled/hpvs_proxy_key_functions.c`、`decompiled/hpvs_030507_key_functions.c` |
| fmmap（`fmmap` + `virtio_fmmap`） | [fmmap/REPORT.md](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/fmmap/REPORT.md>) | `artifacts/fixed/*.bin`、`artifacts/fmmap_fixed_synth.elf`、`artifacts/virtio_fmmap_fixed_synth.elf` | `artifacts/patches.tsv` / `artifacts/patches.json`（18 条） | `decompiled/fmmap_fixed_decomp.c`、`decompiled/virtio_fmmap_fixed_decomp.c`、`decompiled/decomp/` |
| 模块基址与符号（5 个模块） | [../modules/MODULES.md](</home/zzx/projects/kata-kernel-dump/target_dump/modules/MODULES.md>) | `../modules/module_symbols.map`（1,276 条）、`../modules/module_bases.json` | — | — |
| 内建 `dev_pagemap_lazy` | [devpagemap/REPORT.md](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/REPORT.md>) | 大型中间产物已清理 | `artifacts/patches.json` / `artifacts/patches.csv`（63 条） | `decompiled/c/`（23 个函数）、`decompiled/curated_lazy.c` |

### 目录约定

每个组件目录统一采用以下布局（`devpagemap` 根目录另有 `DEVPAGEMAP_LAZY_PORT.md`）：

- `REPORT.md`：分析报告与结论；
- `scripts/`：可复现脚本与辅助分析脚本；
- `decompiled/`：反编译输出、人工整理伪代码或补充反编译文本；
- `artifacts/`：修复后的模块段/内核补丁、合成 ELF、补丁清单、符号恢复结果与测试输出。

## 统一损坏模型

- 目标 dump 的错误是**固定长度、原位单字节替换**，不存在插入/删除或整体地址平移；绝不能通过删字节/移位修复。
- 直接对比干净 `/sys/kernel/btf/vmlinux` 与早期 dump（旧 `direct.bin`，已删除；偏移与 `kimage.full.bin` 相同）的 BTF 切片，差异约 0.495%，常见模式为：读失败写 `0x00`、被两字节前的值复制覆盖（`d[i]=t[i-2]`）、以及少量非零字节被替换。
- 修复规则：只在同一 VA/文件偏移做单字节替换；用 RIP 相对目标、指令对齐、符号 16B 对齐、调用/跳转闭环、链表自洽、字符串/结构体语义逐处验证。
- 函数入口常见真实序列为 `0f 1f 44 00 00 90`（5 字节 ftrace NOP + 1 字节 `0x90`）；损坏后变为 `00 1f 44 00 00 00` 或 `0f 1f 44 00 00 00`；修复保持字节位置，分别补回 `0f` / `90`。

## 各组件核心结论

### Elkeid

- 内核态 EDR/HIDS：kprobe/kretprobe/tracepoint 采集进程、文件、网络、DNS、凭证、模块加载事件；per-CPU trace ring、匿名 `trace_pipe`、白名单/RB 树、KMP 规则、镜像哈希、PSAD 放行、anti-rootkit 扫描。
- 定制点：`trace_set_control` 的 `'O'` 调试分支；`smith_is_trusted_agent` 要求 `capable(CAP_SYS_MODULE)` 且当前 comm 属于 `{driver, rst, elkeid-amd64, elkeid-arm64}`；`trace_instance` 0x90 字节、扩展规则结构含 KMP next 表。
- 版本字符串为字面量 `LKM_VERSION`（构建占位符未替换）。
- 修复：663 条有效补丁（high 661、med-high 1、medium 1），重点覆盖 `filter_ioctl_internal`、`filter_ioctl`、`filter_store`、`trace_read_pipe/get/set/ioctl`、`anti_rootkit_worker` 等。
- 限制：部分 ring-buffer `tb_*`、drvstats/psad 参数、部分 hook print handler 未逐字节修复；报告中已逐项标注。

### HPVS

- `hpvs_030507`：HPVS 3.5.7 的 FUSE/virtiofs/vduse/PFS 具体实现；`hpvs_proxy`：稳定转发层与热升级状态机。
- `hpvs_proxy` 维护 `curr_vsm`/`new_vsm`，约 280 个 `vs_*` 包装转发 VFS/virtio/DMA 调用；sysfs 暴露 `freeze`、`freeze_timeout_s`、`status`、`unload`、`upgrade`、`upgrade_timeout_s`；升级为 8 阶段状态机。
- `hpvs_030507` 提供 FUSE 连接/请求/IO、vduse 控制设备与 IOMMU 域、pfs 子系统和多版本 ABI 兼容/降级检查；字符串记录源码路径 `/data.system.ste.virtualization.bytevs_1.0.0.373/build/proxy/main.c`。
- 修复：`hpvs_proxy.text` 208 处单字节原位修复（65 处入口 + 143 处函数体）；`hpvs_030507.text` 未发现可判定坏点，修复 242 个损坏的符号 `st_value`。
- 限制：两个模块的 init 段已释放/未提取；`hpvs_030507.data` 缺失 2 字节位置未知；module struct 存在损坏字段；030507 中合法指令级零化无法完全排除。

### fmmap / virtio_fmmap

- `fmmap` 为 `/dev/fmmap`（misc minor 123）框架：GUP 钉住用户页，通过 `_PAGE_SPECIAL` PTE 映射到另一进程 VMA；GPL 导出 `fmmap_reg_ops` 允许后端替换全局 `mmap_reg_ops`。
- `virtio_fmmap` 是自定义 virtio 驱动（device id 0x32）：probe 后接管 `fmmap_reg_ops`，经 virtqueue 将 mmid/PFN 数据发给主机侧。
- 发现的安全/可靠性缺陷：`mmid` 泄露 `group_leader` 内核指针；跨线程组 helper 指针污染（写入当前 tg+0x68）；`fmmap_apply_pte` 判空前解引用；无效 mmid 空指针风险；失败路径残留寄存器导致伪成功；mode1 对 EXEC/SHARED VMA 仅告警且使用 `FOLL_FORCE`；缺 `idx<nr_pages` 上界检查；virtio reg/unreg 持 spinlock 睡眠；卸载不恢复 `mmap_reg_ops` 留有悬空指针。
- 与 `dev_pagemap_lazy` 无直接符号调用，仅通过 `ZONE_DEVICE` 页、GUP 和 special mapping 间接协作。
- 修复：18 条单字节补丁（fmmap.data 2、fmmap.rodata 9、virtio_fmmap.text 3、virtio_fmmap.data 4）。

### dev_pagemap_lazy

- 内建于 vmlinux 的 FS_DAX/virtio_pmem 懒映射实现：`create_lazy` 只建直接映射和 dev_pagemap 骨架；访问到 2MB subsection 时由 `ensure_lazy` 建立 vmemmap/`ZONE_DEVICE` 页；卸载由 `release_lazy` 回收。
- 开关链：`virtio_pmem.lazy_pagemap=1` → `virtio_pmem_probe` 置 `nd_region` flags bit 0x20 → `pmem_attach_disk` 走懒路径。
- sysfs：`/sys/kernel/lazy_pagemap/<disk>/{total_subsections,active_subsections,active_bytes,failures}`（只读 0444）。
- 发现 `active_bytes` 按 `active_subsections << 15`（32KB/份）统计，而真实 subsection 为 2MB（应 `<< 21`），口径偏小 64 倍。
- 与 kata-agent 为间接数据关系：根文件系统位于 DAX pmem，访问文件/读取 proc status 会触发 DAX 访问路径和 ensure；未发现内核直接钩子；`kata_agent_proc_status` 是工作负载数据而非内核符号。
- 修复：63 条单字节补丁（62 high、1 medium-high）；`.init.text` 中的 `dev_pagemap_lazy_sysfs_init` 因 dump 空洞无法恢复，普通 `memremap_pages` 等非 lazy 路径仍有未穷尽坏点。

## 验证与复现

各组可复现脚本统一位于 `target_dump/analysis/<组件>/scripts/`，可在仓库根目录直接运行：

- Elkeid：`python3 target_dump/analysis/elkeid/scripts/rebuild.py`（重建文本/补丁/合成 ELF）；`decompile_key_funcs.py` 重新生成反编译。
- fmmap：依次运行 `scripts/apply_patches.py`、`scripts/build_fixed.py`（`decompile_fixed.py` 需 rizin + rz-ghidra）。
- HPVS：依次运行 `scripts/repair_proxy.py`、`scripts/repair_030507_syms.py`、`scripts/repair_body_auto.py`、`scripts/audit_030507.py`、`scripts/audit2_030507.py`、`scripts/build_elf.py`、`scripts/build_030507_elf.py`、`scripts/generate_final.py`。
- devpagemap：保留 BTF/引用检索辅助脚本 `scripts/{parse_btf.py,btf_detail.py,find_refs.py,find_rip.c,xrefscan.c}`；大型工作副本与构建脚本已清理。

所有修复均以原始段为输入并校验 old 字节、补丁 diff 与合成 ELF 重建结果；未修改 `target_dump/modules/extracted/`、`target_dump/kimage.full.bin` 等输入。

## 主线移植

`dev_pagemap_lazy` 已移植到主线 Linux 6.6.95，移植说明、QEMU 测试与目标收益测算见 [devpagemap/DEVPAGEMAP_LAZY_PORT.md](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/DEVPAGEMAP_LAZY_PORT.md>)，补丁见 [dev_pagemap_lazy_6.6.95.patch](</home/zzx/projects/kata-kernel-dump/dev_pagemap_lazy_6.6.95.patch>)。
