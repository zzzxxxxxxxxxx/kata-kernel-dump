# dev_pagemap_lazy 行为分析、损坏修复与反编译报告

> 目标：6.6.95.bck.4-rc6-amd64（GCC 12.2.0）内建厂商代码 `dev_pagemap_lazy`（源码路径字符串 `mm/dev_pagemap_lazy.c`），内置于目标内核 vmlinux，不是独立模块。  
> 分析对象：`target_dump/kimage.full.bin`（38,579,200 = 0x24CAC00 字节，file offset 0 = 目标 `_text`；旧 `direct.bin` 已删除，两者偏移同源，运行时基址 `0xffff87ff81000000`，链接基址 `0xffffffff81000000`，KASLR slide = `-0x780000000000`）。  
> 类型真值：`target_dump/btf_sysfs.bin`（干净内核 BTF，sha256 `72854f4a819efb402b74093078dfeca8bfa2f85d8593541fbcf76db348200158`；127762 类型）。  
> 约束：未调用任何 `mcp__rea__*`（共享会话会互相覆盖）；未修改原始 dump；所有修复均为**原位单字节替换**，不删字节、不移位。

## 0. 结论摘要

- `dev_pagemap_lazy` 是厂商对 **FS_DAX/device-dax pmem（virtio_pmem）** 的按需（lazy）`struct page`/vmemmap 映射改造：`dev_pagemap_create_lazy` 只登记整个 DAX 物理区间、建立直接映射与 `dev_pagemap` 引用骨架，不一次性为全区间建立 `struct page`；真正访问某个 2MB subsection（512 个 4KB 页）时，由 `dev_pagemap_ensure_lazy` 才建立该 subsection 的 vmemmap、`ZONE_DEVICE` 页和 subsection map。
- 触发开关是 `virtio_pmem.lazy_pagemap`（bool，默认/本 dump cmdline 为 `=1`）；`virtio_pmem_probe` 读取该参数后给 `nd_region` 设置自定义 flag bit5（`0x20`，本文暂命名 `ND_REGION_LAZY_PAGEMAP`）；`pmem_attach_disk` 看到该 bit 后走 `dev_pagemap_create_lazy`，否则走普通 `devm_memremap_pages`。
- 相关 sysfs 统计为 `/sys/kernel/lazy_pagemap/<disk_name>/{total_subsections,active_subsections,active_bytes,failures}`（路径由 `lazy_pagemap` 字符串、kobject 父子关系和属性表推断；mode=0444，只读）。
- 生命周期核心函数均位于 `0xffff87ff81360xxx`–`0xffff87ff81361xxx`：`create_lazy@0x81360d80`、`ensure_lazy@0x813611f0`、`release_lazy@0x81361660`；pmem 集成位于 `0xffff87ff81873xxx`–`0xffff87ff81874xxx`。
- 共完成 **63 处**单字节原位修复（均写入 `patches.json`/`patches.csv`；62 处 high、1 处 medium-high），修复后核心函数可被 rizin + rz-ghidra 正常反编译；仍不可恢复的主要是 `.init.text` 缺失区中的 `dev_pagemap_lazy_sysfs_init`（初始化代码本身在 dump 的读失败洞中），以及未逐一修复的普通 `memremap_pages`/`memunmap_pages`/部分 pmem 非 lazy 路径。
- 关键发现之一：`active_bytes` 的实现为 `active_subsections << 15`（32768 字节/份），而真实 subsection 为 512 页 = 2MB（应 `<< 21`），统计口径与真实映射字节数相差 64 倍；详见 §8.2。
- 与 kata-agent 的关系是数据/工作负载层面的：本机 cmdline 为 `root=/dev/pmem0p1 rootflags=dax`，kata-agent 的可执行文件与根文件系统位于 DAX pmem 设备上；访问这些文件会经 DAX direct-access/fault 路径调用 `pmem_dax_direct_access` 等并触发 `ensure_lazy`。未发现 `kata_agent_proc_status` 与 `dev_pagemap_lazy` 之间的内核直接钩子或 proc 接口；“kata_agent_proc_status”在 dump 中出现在 guest 工作负载/环境数据区（file offset 0x282194b），不是内核导出符号。

## 1. 证据、地址约定与分析方法

- 地址换算：`runtime VA = 0xffff87ff81000000 + file_offset`；`link VA = runtime VA - 0x780000000000`。dump 中指针已按运行时地址重定位。
- 输入重复 dump 核对：原始两次 dump 的 sha256 相同（`6cbdf830fccff299bcb1773d9e55c79e353373e905caeabf014f98bdb3f4dedd`），不是新的独立样本；早期修复副本（旧 `direct.bin`，已删除）sha256 为 `542a22375f70b02e7fcb2fad0a5d48e63e86bb45dcdc1120a7fc97727089af14`；当前镜像输入为 `kimage.full.bin`（sha256 `e26367b3bf3b…`）。
- 损坏模型（由 lead 与本组核对）：与干净 BTF 比对同一长度文件有 28465 字节差异（约 0.495%），全部为同偏移字节替换而非缺失/插入；典型为 `0x00` 零化、NOP 或 RIP-relative 指令前缀/操作数被零化，以及少数字节等于两字节前的值。因此修复策略为**原位单字节替换**，绝不删除或移动字节。
- 方法：干净 BTF 解析类型与函数名 → 用已知本地 6.6.95 源码/BTF 结构定位函数与字符串 → 以运行时基址反汇编、引用扫描、`xa`/`dev_pagemap` 结构偏移分析 → 逐处验证字节后修补 `artifacts/patches.json` → 构建工作副本与合成 ELF → `rizin 0.9.1 + rz-ghidra 0.9.0-1.1` 反编译。
- 反编译用合成 ELF 以运行时基址 `0xffff87ff81000000` 为基址，`.text` `[0,0x1000000)`、`.data` `[0x1000000,0x3400000)`，并注入目标函数/助手函数符号；大型合成 ELF、工作副本与构建脚本已在仓库清理时移除，当前保留 `decompiled/` 反编译输出与 `artifacts/patches.*`。

## 2. 组件定位与用途

### 2.1 代码归属与名称

- BTF 中存在函数类型与结构体：`struct dev_pagemap_lazy`（size 0x78）、`struct dev_pagemap_lazy_sysfs`（size 0x48）、`struct dev_pagemap_lazy_attribute`（size 0x28）、`enum dev_pagemap_lazy_stat`；字符串 `mm/dev_pagemap_lazy.c` 位于 file offset 0x11f5691（runtime `0xffff87ff821f5691`）。
- 函数名来自干净 BTF：`dev_pagemap_lazy_sysfs_init`、`dev_pagemap_add_lazy_stats`、`dev_pagemap_release_lazy`、`dev_pagemap_ensure_lazy`、`dev_pagemap_create_lazy`、`dev_pagemap_lazy_percpu_release`、`dev_pagemap_lazy_sysfs_release`、`dev_pagemap_lazy_stat_show`，以及 pmem 侧 `pmem_lazy_release`。
- 该实现与主线 6.6.95 `mm/memremap.c` 的 `memremap_pages`/`free_zone_device_page`/`get_dev_pagemap`/`pgmap_pfn_valid` 共同工作，但对 FS_DAX `pmem` 增加了 vendor 的 lazy flags、分段建立 vmemmap 的逻辑、sysfs 统计和 pmem 侧 ensure 挂钩。

### 2.2 设计目的（由行为推断）

- 普通 `devm_memremap_pages` 路径对 pmem 整个物理 range 调用 `memremap_pages`：提前执行 `pagemap_range`，一次性 `arch_add_memory`/`move_pfn_range_to_zone`/`memmap_init_zone_device` 并建立全量 `struct page`/vmemmap，同时为整段 range 取 `percpu_ref` 引用。对大容量 pmem（尤其 Kata/VM 根盘）会带来明显的启动/首访延迟与内存占用。
- lazy 路径将这个工作拆为：
  1. `create_lazy`：验证 FS_DAX、2MB 对齐、区间无冲突、热插拔范围合法；登记 `pgmap_array`、PAT `track_pfn_remap`、建立 `dev_pagemap` 的 `percpu_ref`/`completion` 和顶层 direct-map 映射；此时**不**为每个 2MB subsection 初始化 `struct page`/vmemmap。
  2. `ensure_lazy`：在 DAX direct-access、recovery write/clear poison 等实际访问到某个 pfn 范围时，按 2MB subsection 惰性建立 vmemmap/struct page、移动到 `ZONE_DEVICE`、初始化 device page、设置 subsection map、增加 `pgmap->ref` 计数（每 subsection 512 个引用）；后续访问该 subsection 直接由 ready bitmap 快速命中。
  3. `release_lazy`：设备卸载时停止新 ensure，回收所有 active subsection，释放 `pgmap` 引用并等待 completion，拆除直接映射、PAT、`pgmap_array`、sysfs 和 xarray。

### 2.3 sysfs 统计

- `total_subsections`：范围总 subsection 数 `nr_subsections`。
- `active_subsections`：已 ensure 的 section 数（`active_subsections` 原子计数）。
- `active_bytes`：代码按 `active_subsections << 15` 展示（口径疑点见 §8.2）。
- `failures`：ensure 失败次数。

### 2.4 与 Kata Containers / kata-agent proc status 的关系

- dump 中多处 boot cmdline 含 `virtio_pmem.lazy_pagemap=1`、`root=/dev/pmem0p1 rootflags=dax,data=ordered,errors=remount-ro`（如 file offset 0x25d24b7 区域）。这说明本 dump 的根文件系统位于 pmem0，并以 FS_DAX 方式访问，且 lazy 模式启用。
- dump 的 guest 内存/字符串区可见 `/usr/bin/kata-agent`、`Kata Containers Agent`（file offset 0x28c7e59 附近）与 `kata_agent_proc_status`（file offset 0x282194b 附近），后者位于用户态/环境数据，不是内核函数、sysfs 属性或 tracepoint。
- 关系链（间接）：`kata-agent` 及其服务的进程启动、`/proc/<pid>/status` 等读取所依赖的根文件系统文件位于 `/dev/pmem0p1`；FS_DAX 文件访问通过 `pmem_dax_direct_access`/fault 路径进入 pmem DAX 驱动，该路径在 `pmem->lazy != NULL` 时调用 `dev_pagemap_ensure_lazy` 按需弹出对应 2MB subsection 的 struct page。也就是说，Kata 的运行/探活/读取 proc status 相关文件访问会对 lazy pmem 产生按需映射，但 `dev_pagemap_lazy` 本身不提供 proc/kata 专用接口，也不解析 `/proc` 内容。
- 安全/运维含义：由于根盘访问按需 mapping，系统启动只映射实际访问到的 subsection；若关键热路径触发大量新 subsection，首次访问会出现 vmemmap 构造延迟；统计可通过 sysfs 观察。

## 3. 初始化与退出流程

### 3.1 boot 参数与 `nd_region` flag

- 参数元数据：`__param` 表 file offset `0x13dd168` 处 `struct kernel_param`：name 指向 file offset `0x105ae10` 的字符串 `virtio_pmem.lazy_pagemap`；ops = `param_ops_bool`（runtime `0xffff87ff82296660`）；perm = `0x124`；arg = runtime `0xffff87ff83684968`（file offset `0x2684968`），dump 中 4 字节值为 `1`。
- boot cmdline 证据：file offset 0x25d24b7、0x25d37e6、0x284ac39、0x28b0b78、0x2a929c3、0x2af9c39、0x2b89c39、0x2bdec39 等出现 `virtio_pmem.lazy_pagemap=1 ...`。
- `virtio_pmem_probe` 位于 runtime `0xffff87ff81877990`（driver `virtio_pmem` 结构在 file `0x1c56600`，probe@0xc0=`0x81877990`，remove@0xd0=`0x81877950`）：
  - 约 `0x877c0a`/`0x877c13` 先设置 `ndr_desc.flags` 的 bit0(0x01) 与 bit3(0x08)；
  - 约 `0x877c1c` 执行 `cmp byte [rip+0x1e0cd45],0`，目标正是 `0xffff87ff83684968`（`virtio_pmem.lazy_pagemap`）；
  - 若为 1，则约 `0x877c9d` 执行 `lock or byte [rsp+0x88],0x20`，给 `nd_region` flags 置 bit5（`0x20`，本文称 `ND_REGION_LAZY_PAGEMAP`），随后调用 `nvdimm_pmem_region_create`（`0xffff87ff81869ab0`）。
- `pmem_attach_disk` 在 `0xffff87ff81874b0e` 读取 `mov rax,[r15+0x318]; test al,0x20; jnz 0xffff87ff81874d00`；命中后进入 lazy 路径，否则走普通 `devm_memremap_pages`（`0x874d64`）。

### 3.2 sysfs 根初始化（缺失，仅能推断）

- BTF 有 `dev_pagemap_lazy_sysfs_init(void) -> int`，但候选代码位于 `.init.text`；dump 的读失败 hole 覆盖了内核 `.init.text`（manifest holes：0x1e00000、0x1f00000、0x2300000、0x2400000 等整块读失败/零化），整个 54MB 数据中字符串 `lazy_pagemap`（file 0x11f5678）和 `mm/dev_pagemap_lazy.c`（0x11f5691）均没有 RIP-relative 代码引用，说明初始化调用点/代码不可读。
- 数据证据：全局变量 runtime `0xffff87ff83605cb0`（file 0x2605cb0）在 dump 中值为 `0xffff80000489ec40`，`dev_pagemap_add_lazy_stats` 将其作为 `kobject_init_and_add` 的 parent kobject；字符串 `lazy_pagemap` 紧邻该模块字符串区且无其他引用，结合拓扑可推断 `dev_pagemap_lazy_sysfs_init` 的作用是创建 `/sys/kernel/lazy_pagemap` 根 kobject 并写入该全局指针（若失败返回错误），随后 `add_lazy_stats` 在其下创建 `<disk_name>` 子 kobject。该路径名和 initcall 级别为推断，无法从当前 dump 直接反汇编验证。
- 同一地址 `0xffff87ff83605cb0` 在 `create_lazy` 中作为 `__mutex_init`/`__init_swait_queue_head` 的 lockdep key 实参（`lea rdx,[...]`），且 dump 内容为堆指针。lockdep 仅以键地址做分类，不依赖该 8 字节内容，因此代码可同时把它们当作 sysfs parent 指针存储与键地址使用；这属于观察到的二进制布局事实，源码级意图无法从 dump 单独确定。

### 3.3 `pmem_attach_disk` 集成（runtime `0xffff87ff81874730`）

1. 入口 16B 对齐 NOP（`0f 1f 44 00 00 90`，patch #62 修复 0x874735 的 `90`）后 `push rbp...`；参数 `rdi=dev`、`rsi=ndns`；`r15=to_nd_region(dev->parent)`、`r12=dev`、`r13=ndns`、`rbx=devm_kzalloc(dev, 0x128, 0xdc0)`（`struct pmem_device`，大小 0x128）。
2. 读取 `dev->numa_node`（`dev+0x280`）到栈 `[rsp+0x10]`；从 `ndns->res.start@end+0x2f8` / `end@+0x300` 取物理地址与大小写入 `pmem->phys_addr@0`、`pmem->size@0x20`。
3. `0x874a30` 附近建立 `dax_operations` 指针（patch #63 修复 0x874a2f 的 REX.W `0x48`）：`lea rsi,[0xffff87ff8231f340]`，调用 `alloc_dax`，返回存入 `pmem->dax_dev@0x78`。真正的 `dax_operations@file 0x131f340` 四字段为：`direct_access=0xffff87ff81874f80`、`dax_supported=0`、`zero_page_range=0xffff87ff818742b0`、`recovery_write=0xffff87ff81873fc0`。
4. 选择 lazy 分支：`0x874b0e` 检查 `nd_region->flags & 0x20`；若置位跳 `0x874d00`：
   - `rdi=&pmem->pgmap`（`pmem+0x88`）、`esi=nid`、`rdx=&pmem->virt_addr`（`pmem+0x18`），调用 `dev_pagemap_create_lazy`；
   - `cmp rax,-0x1000; ja` 即 `IS_ERR(lazy)` 则转错误路径；
   - 成功：`rcx=name "pmem_lazy_release"`（file 0x1258003）、`rsi=action 0xffff87ff81873dc0 (pmem_lazy_release)`、`rdi=dev`、`rdx=lazy`，调用 `0xffff87ff818409f0`（`devm_add_action_or_reset`/`__devm_add_action_or_reset`）；失败则 `dev_pagemap_release_lazy(lazy)` 并报错；成功把 lazy 存入 `pmem->lazy@0x120`，跳 `0x874b24`。
   - 未置位时：`0x874d64` 调 `devm_memremap_pages(dev, &pmem->pgmap)`（普通 eager 路径）。
5. `0x874b76` 调 `device_add_disk(dev, disk, pmem_attribute_groups)`；随后 `0x874b8c` 读取 `pmem->lazy@0x120`，非空则 `dev_pagemap_add_lazy_stats(lazy, name)`（`rsi=[rsp+0x18]`，为 disk name）；失败走 `0x874cc6`，`dev_warn(dev, "failed to create lazy pagemap stats: %d\n"@0x1258080, ret)` 并回滚。
6. 成功路径注册 `devm_add_action_or_reset(dev, pmem_release_disk@0x81873bf0, pmem, "pmem_release_disk"@0x1258015)`。
7. `pmem_attach_disk` 非 lazy 路径及其他异常分支仍有多处未修损坏字节（如 0x874a8d/0x874ad7/0x874af9/0x874bc2/0x874c22/0x874c5b/0x874cc0 附近）；lazy 核心分支（0x874b0e–0x874d64）在补丁后已可读并与反汇编核对。

### 3.4 访问时按需 ensure 与卸载时 release

- FS_DAX 数据访问链：DAX core → `pmem_dax_direct_access`（`0xffff87ff81874f80`）→ `__pmem_direct_access` 得到 `pfn`；若 `pmem->lazy` 非空，则对 `(*pfn & 0xfffffffffffff)`、`min(len, nr_pages)` 调用 `dev_pagemap_ensure_lazy`，成功才返回 `len`；失败返回错误码。
- poison 清除/恢复写链：`pmem_recovery_write` → `__pmem_clear_poison` → 在 `pmem->lazy` 非空时先按 `pfn_start=(phys_addr+offset)>>12`、`nr=ceil((phys_addr+offset+len)/4096)-pfn_start` 调 `ensure_lazy`；失败直接返回，不走 `nvdimm_clear_poison`。
- 卸载链：`devm` action `pmem_lazy_release`（`0xffff87ff81873dc0`，NOP 后 `jmp dev_pagemap_release_lazy`）→ `dev_pagemap_release_lazy` 回收全部 active subsection 并释放 lazy 对象。

### 3.5 普通 `devm_memremap_pages` 路径对照

- `devm_memremap_pages@0x81360600`：调用 `memremap_pages(pgmap, dev->numa_node)`，成功则 `__devm_add_action(dev, devm_memremap_pages_release@0x8135ffe0, pgmap, "devm_memremap_pages_release")`；失败或 add_action 失败时 `memunmap_pages(pgmap)`。
- `memremap_pages@0x8135fff0` 与 `memunmap_pages@0x8135fd40` 是主线风格的通用实现，包含 `percpu_ref_init(&pgmap->ref, dev_pagemap_percpu_release@0x8135fcd0,...)`、`pgmap_array_*`、`pagemap_range` 等；它们不是 lazy 的核心路径，且当前 dump 中仍有多处 `0x00` 损坏，仅部分可读。

## 4. 关键数据结构、全局表与字段偏移

### 4.1 `struct dev_pagemap_lazy`（BTF id 114380，size 0x78）

| 偏移 | 字段 | 类型/含义 |
|---|---|---|
| 0x00 | `pgmap` | `struct dev_pagemap *`，所属 pmem 的 pgmap |
| 0x08 | `start_pfn` | `unsigned long`，`pgmap->range.start >> 12` |
| 0x10 | `end_pfn` | `unsigned long`，`(pgmap->range.end >> 12) + 1` |
| 0x18 | `nr_subsections` | `(end_pfn-start_pfn) >> 9`，每 section 512 页=2MB |
| 0x20 | `ready` | `unsigned long *` bitmap，每 bit 一个 2MB section |
| 0x28 | `active` | `struct xarray`：xa_lock@0x28, xa_flags@0x2c, xa_head@0x30；保存已 ensure section 的 entry（entry[0]=pfn） |
| 0x38 | `lock` | `struct mutex`，串行化 ensure/release 与状态检查 |
| 0x58 | `active_subsections` | `atomic_long_t`，已建立 section 计数 |
| 0x60 | `failures` | `atomic_long_t`，ensure 失败次数 |
| 0x68 | `sysfs` | `struct dev_pagemap_lazy_sysfs *`，stat kobject 对象 |
| 0x70 | `dying` | `bool`，release 开始后禁止新的 ensure |
| 0x74 | `nid` | `int`，NUMA 节点（-1 表示运行时取当前节点） |

### 4.2 `struct dev_pagemap_lazy_sysfs`（size 0x48）与属性对象

- `dev_pagemap_lazy_sysfs`: `kobj`@0x00（`struct kobject`，大小 0x40），`lazy`@0x40（`struct dev_pagemap_lazy *`）。`dev_pagemap_add_lazy_stats` 分配 0x48 字节并用 `kobject_init_and_add` 注册。
- `struct dev_pagemap_lazy_attribute`（size 0x28）：`kobj_attribute kattr`@0x00（`attribute`@0x00, `show`@0x10, `store`@0x18），`enum dev_pagemap_lazy_stat stat`@0x20。目标内核实际属性对象的地址间隔为 0x40（链接对齐/分节填充），属性表数组位于 runtime `0xffff87ff82bdc7c0`。
- 属性表（数组顺序及 stat 值，运行时地址）：

| 地址 | name 字符串地址 | name | mode | show | stat |
|---|---|---|---|---|---|
| 0xffff87ff82bdc8c0 | 0xffff87ff821f56d0 | `total_subsections` | 0x124 (0444) | 0xffff87ff81360c30 | 0 |
| 0xffff87ff82bdc880 | 0xffff87ff821f56bd | `active_subsections` | 0x124 | 0xffff87ff81360c30 | 1 |
| 0xffff87ff82bdc840 | 0xffff87ff821f56b0 | `active_bytes` | 0x124 | 0xffff87ff81360c30 | 2 |
| 0xffff87ff82bdc800 | 0xffff87ff821f56a7 | `failures` | 0x124 | 0xffff87ff81360c30 | 3 |

- attribute group：`0xffff87ff82bdc7a0` 指向 group `0xffff87ff822ad880`，其 `attrs@+0x18` = `0xffff87ff82bdc7c0`，`name=NULL`、`is_visible=0`、`is_bin_visible=0`。
- kobj_type：runtime `0xffff87ff822ad840`，`release@+0x8` = `0xffff87ff81360c10`（`dev_pagemap_lazy_sysfs_release`），`sysfs_ops` = `0xffff87ff82347010`，`default_groups` = `0xffff87ff82bdc7a0`，名称/其他字段按 BTF `struct kobj_type`。

### 4.3 `struct dev_pagemap` 与 pmem 相关字段

- `struct dev_pagemap`（BTF id 653，size 0x98）：`altmap@0x00`（vmem_altmap 0x30）、`ref@0x30`（percpu_ref 0x10）、`done@0x40`（completion 0x20）、`type@0x60`、`flags@0x64`、`vmemmap_shift@0x68`、`ops@0x70`、`owner@0x78`、`nr_range@0x80`、`range@0x88`（range.start@0x88/end@0x90）。
- `struct pmem_device`（BTF id 20430 附近，size 0x128）：`phys_addr@0`、`data_offset@0x8`、`pfn_flags@0x10`、`virt_addr@0x18`（create_lazy 通过 kaddr 输出写 `page_offset_base + range.start`）、`size@0x20`、`pfn_pad@0x28`、`bb_state@0x30`、`bb@0x38`（其首字段 struct device* 供 `bb.dev`）、`dax_dev@0x78`、`disk@0x80`、`pgmap@0x88`、`lazy@0x120`。
- `struct dev_pagemap_ops`（size 0x18）：`page_free@0x0`、`migrate_to_ram@0x8`、`memory_failure@0x10`。fsdax 的 ops 位于 runtime `0xffff87ff8231f2e0`：`page_free=0,migrate_to_ram=0,memory_failure=0xffff87ff81873d90`（`pmem_pagemap_memory_failure`）。
- `struct dax_operations` 位于 runtime `0xffff87ff8231f340`：`direct_access=0xffff87ff81874f80`、`dax_supported=0`、`zero_page_range=0xffff87ff818742b0`、`recovery_write=0xffff87ff81873fc0`。
- `struct page`（size 0x40）：`flags@0`、`union{compound_head,pgmap}@8`、`mapping@0x18`、`page_type@0x30`、`_refcount@0x34`；`pgmap` 指针可由 `page->pgmap`（+8）读取，release 时由 `vmemmap_base + pfn*0x40` 取页。
- `struct percpu_ref`（size 0x10）：`percpu_count_ptr@0`、`data@0x8`；`percpu_ref` 位于 pgmap+0x30，`complete` 回调通过 `ref+0x10` 即 `&pgmap->done` 找到 completion。

### 4.4 全局变量、指针与关键表（runtime 地址；括号为 file offset）

| 地址 | 作用/内容 | 证据 |
|---|---|---|
| `0xffff87ff83605ca0` (0x2605ca0) | `pgmap_array`（xarray）；dump 时 xa_head 非空 | `get_dev_pagemap`/`pgmap_array_*` RIP 引用；快照值 0xffff800004258ffa |
| `0xffff87ff83605cb0` (0x2605cb0) | sysfs 父 kobject 指针，dump 值 `0xffff80000489ec40`；也被 create_lazy 用作 lockdep key 地址 | add_lazy_stats `mov rdx,[...]`，create_lazy `lea rdx,[...]` |
| `0xffff87ff83684968` (0x2684968) | `virtio_pmem.lazy_pagemap` bool 变量，dump 值 1 | `virtio_pmem_probe` 0x877c1c `cmp byte [rip+...],0`；`__param` 记录 |
| `0xffff87ff8234c5c8` (0x34c5c8) | `page_offset_base` | create_lazy 使用其与 range.start 计算 `virt_addr` |
| `0xffff87ff8234c5b8` (0x34c5b8) | `vmemmap_base` | release 中 `vmemmap_base + pfn*0x40` 计算 struct page |
| `0xffff87ff836030d8` (0x26030d8) | `mem_section` 数组基址指针 | create_lazy/ensure_lazy 检查 section flags 与 subsection map |
| `0xffff87ff83605c90` (0x2605c90) | 与 `devmap_managed` static branch 相关键区域（推断） | devmap_managed_enable_get/put 引用 |
| `0xffff87ff822ad840` (0x12ad840) | dev_pagemap_lazy kobj_type | add_lazy_stats `lea rsi,[...]`；code refs |
| `0xffff87ff82bdc7a0` (0x1bdc7a0) | attribute_group（`attrs=0xffff87ff82bdc7c0`） | ktype default_groups |
| `0xffff87ff82bdc7c0` (0x1bdc7c0) | 属性指针数组（4 个 attr + NULL） | 内存读取核对 |
| `0xffff87ff8231f2e0` (0x131f2e0) | fsdax dev_pagemap_ops（memory_failure=0x81873d90） | qword 表 + BTF |
| `0xffff87ff8231f340` (0x131f340) | pmem dax_operations | pmem_attach_disk `lea rsi,[...]`，patch #63 校准 |
| `0xffff87ff823dd168` (0x13dd168) | `struct kernel_param` (lazy_pagemap) | name→0xffff87ff8205ae10 |
| `0xffff87ff8205ae10` (0x105ae10) | 字符串 `virtio_pmem.lazy_pagemap` | string dump |

### 4.5 关键字符串表（runtime 地址 = base + file offset）

| file offset | runtime 地址 | 字符串 | 用途/引用 |
|---|---|---|---|
| 0x11f565c | 0xffff87ff821f565c | `devm_memremap_pages_release` | devm action 名称 |
| 0x11f5678 | 0xffff87ff821f5678 | `lazy_pagemap` | sysfs 根名称（init.text 缺失，无代码引用） |
| 0x11f5685 | 0xffff87ff821f5685 | `&lazy->lock` | create_lazy mutex_init 名称 |
| 0x11f5691 | 0xffff87ff821f5691 | `mm/dev_pagemap_lazy.c` | 源码路径字符串 |
| 0x11f56a7 | 0xffff87ff821f56a7 | `failures` | sysfs attr |
| 0x11f56b0 | 0xffff87ff821f56b0 | `active_bytes` | sysfs attr |
| 0x11f56bd | 0xffff87ff821f56bd | `active_subsections` | sysfs attr |
| 0x11f56d0 | 0xffff87ff821f56d0 | `total_subsections` | sysfs attr |
| 0x11c015a | 0xffff87ff821c015a | `&x->wait` | init_completion swait 名称 |
| 0x11f20a0 | 0xffff87ff821f20a0 | `\x014Hotplug memory [%#llx-%#llx] exceeds maximum addressable range [%#llx-%#llx]\n` | mhp_range_allowed 告警 |
| 0x1254544 | 0xffff87ff82254544 | `%s` | kobject_init_and_add fmt |
| 0x1286ed5 | 0xffff87ff82286ed5 | `%llu\n` | sysfs_emit fmt |
| 0x1258003 | 0xffff87ff82258003 | `pmem_lazy_release` | devm action 名称 |
| 0x1258015 | 0xffff87ff82258015 | `pmem_release_disk` | devm action 名称 |
| 0x1258080 | 0xffff87ff82258080 | `failed to create lazy pagemap stats: %d\n` | pmem_attach_disk dev_warn |
| 0x1258028 | 0xffff87ff82258028 | `%s %s: notify: unknown event: %d\n` | nd_pmem_notify（非 lazy ops） |
| 0x105ae10 | 0xffff87ff8205ae10 | `virtio_pmem.lazy_pagemap` | module/bool 参数名 |

## 5. 接口清单与调用链

### 5.1 sysfs 接口

- 根：`/sys/kernel/lazy_pagemap/`（推断，来自 `lazy_pagemap` 字符串 + global parent kobject）。
- 子对象：`<disk_name>/`（由 `pmem_attach_disk` 传入 disk name；`kobject_init_and_add` fmt `%s`）。
- 子属性（只读，0444）：`total_subsections`、`active_subsections`、`active_bytes`、`failures`，均由 `dev_pagemap_lazy_stat_show`（0x81360c30）通过 `sysfs_emit` 输出 `%llu\n`。
- 没有发现 kprobe、tracepoint、ioctl、proc 私有接口、debugfs、misc char dev 或其他 fops；lazy 模块仅通过 sysfs、module param、内核内部函数指针（`dax_operations`/`dev_pagemap_ops`/`percpu_ref` release 回调）与外部交互。

### 5.2 主要调用链

1. **初始化/挂载**：
   `boot cmdline virtio_pmem.lazy_pagemap=1` → `virtio_pmem_probe@0x81877990` 读 `0xffff87ff83684968` → 设置 `nd_region->flags |= 0x20` → `nvdimm_pmem_region_create` → `pmem_attach_disk@0x81874730` → `dev_pagemap_create_lazy@0x81360d80` → `devm_add_action_or_reset(dev, pmem_lazy_release, lazy)` → `device_add_disk` → `dev_pagemap_add_lazy_stats(lazy, disk_name)`。
2. **DAX 访问时映射**：
   FS_DAX read/mmap/fault/recovery → `pmem_dax_direct_access@0x81874f80`（或 `pmem_recovery_write@0x81873fc0`/`__pmem_clear_poison`）→ `dev_pagemap_ensure_lazy@0x813611f0` → 建立 vmemmap/struct page/`ZONE_DEVICE`/subsection map → 返回；后续同 section 走 ready bitmap 快路径。
3. **页释放/引用**：
   `free_zone_device_page@0x81360af0` → `pgmap->ops->page_free`（fsdax 为 NULL，因此设备侧一般不会走该 path；若 ops 缺失会 WARN/`ud2`）→ 对 PRIVATE/COHERENT 调 `put_dev_pagemap`；对 FS_DAX 等重置 page refcount=1。
4. **卸载**：
   devm action `pmem_lazy_release@0x81873dc0` → `dev_pagemap_release_lazy@0x81361660` → 删除 sysfs kobject、设 `dying`、回收 ready/active section、`percpu_ref_kill_and_confirm` + `percpu_ref_put_many` + `wait_for_completion` → 拆直接映射/PAT/pgmap_array/static key/lazy 内存。

## 6. 关键函数逐个行为与时序

### 6.1 `dev_pagemap_lazy_sysfs_init`（位置未恢复）

- BTF 签名 `int dev_pagemap_lazy_sysfs_init(void)`，位于 `.init.text`；当前 dump 的 init.text 读失败区不可用，无法给出地址/反汇编。
- 推断：创建全局 sysfs 根 kobject（字符串 `lazy_pagemap`，父 kobject 推测为 `kernel_kobj`），将指针写入 `0xffff87ff83605cb0`；失败返回负错误码，成功返回 0。需以干净内核原始镜像/带符号 vmlinux 或运行时 `/proc/kallsyms` 复核。

### 6.2 `dev_pagemap_add_lazy_stats`（`0xffff87ff81360cc0`）

- 参数检查顺序：`lazy==NULL` → `-EINVAL`(-22)；全局 parent 指针 `[0xffff87ff83605cb0]==0` → `-ENODEV`(-19)；`name==NULL || *name==0` → `-ENODEV`；
- `kmalloc_trace(cache 0xffff87ff8234fba8, gfp 0xdc0, size 0x48)` 分配 `dev_pagemap_lazy_sysfs`；失败返回 `-ENOMEM`(-12)；
- `kobj+0x40 = lazy`，`kobject_init_and_add(&kobj, ktype 0xffff87ff822ad840, parent=global, fmt="%s", name)`；失败 `kobject_put(&kobj)` 并返回错误；成功 `lazy->sysfs = kobj`，返回 0。
- 调用点：`pmem_attach_disk` 成功 `device_add_disk` 后；失败仅 `dev_warn`（警告但不阻止磁盘？在目标代码中失败会跳 0x874cc6 并 del_gendisk 错误路径，需以完整未损坏非核心路径确认；核心 lazy 分支中 fail 传播到错误路径）。

### 6.3 `dev_pagemap_lazy_stat_show`（`0xffff87ff81360c30`）

- `attr->stat = *(u32 *)(attr+0x20)`；`lazy = *(u64 *)(kobj+0x40)`（kobject 位于 `dev_pagemap_lazy_sysfs` 首字段）。
- switch：0→`lazy->nr_subsections` (+0x18)；1→`lazy->active_subsections` (+0x58)；2→`active_subsections << 15`；3→`failures` (+0x60)；其他→0；统一 `sysfs_emit(buf, "%llu\n", v)`。
- 无锁读取：统计字段为 `atomic_long_t`，但 show 使用普通 64-bit load（没有 `atomic_long_read` 语义区别在 x86 上等价，但非原子快照；可能读到瞬时不一致，属于统计精度可接受范围）。

### 6.4 `dev_pagemap_lazy_sysfs_release` / `dev_pagemap_lazy_percpu_release`

- `sysfs_release@0x81360c10`：入口 NOP+90 后直接 `jmp kfree`（`0xffff87ff812dc810`），语义 `kfree(kobj)`；`kobject` 释放回调不得做其他操作。
- `lazy_percpu_release@0x81360c20`：入口 NOP+90 后 `add rdi,0x10`，`jmp complete`（`0xffff87ff81139c90`）；即 `complete(&pgmap->done)`（因为 `ref` 在 `pgmap+0x30`，`+0x10` 得 `done@+0x40`）。
- 对照 `dev_pagemap_percpu_release@0x8135fcd0` 实现相同，用于普通 `memremap_pages` 的 `pgmap->ref`；lazy 路径在 `create_lazy` 的 `percpu_ref_init` 明确使用 `0x81360c20`。

### 6.5 `dev_pagemap_create_lazy`（`0xffff87ff81360d80`）

**输入/输出**：`pgmap`（`struct dev_pagemap*`）、`nid`、`kaddr`（`void **`，成功后写入 `page_offset_base + range.start`，即 pmem`virt_addr`）。返回 `lazy*` 或 `ERR_PTR`。

**流程（按反汇编顺序）**：
1. `start_pfn = pgmap->range.start >> 12`，`end_pfn = (pgmap->range.end >> 12)+1`；要求 `end_pfn>start_pfn` 且起始/长度均与 0x1ff（512 页=2MB）对齐；否则 `-EINVAL`。
2. `lazy = kmalloc_trace(cache 0xffff87ff8234fbd8, gfp 0xdc0, 0x78)`；失败 `-ENOMEM`。填 `pgmap/start_pfn/end_pfn/nr_subsections=(end-start)>>9/nid`；`mutex_init(&lazy->lock,"&lazy->lock", key)`；`active` xarray 置零；`ready = kzalloc(BITS_TO_LONGS(nr_subsections)*8, 0xdc0)`；失败 `-ENOMEM`。
3. 参数限制：`pgmap->type==3`（`MEMORY_DEVICE_FS_DAX`）、`nr_range==1`、`vmemmap_shift==0`、`!(pgmap->flags & 1)`；否则 `-EINVAL`。range.start 和 range size 必须 2MB 对齐；否则 `-EINVAL`。
4. `region_intersects(start,size,0x200,0)==1`；否则 `-ENOENT`。
5. 构造 `struct mhp_params`：`params.pgprot = cc_mkdec((0x8000000000000163ULL | sme_me_mask) & __default_kernel_pte_mask)`，`params.pgmap=pgmap`，其余 0。
6. `init_completion(&pgmap->done)`（`done=0`，`__init_swait_queue_head(&pgmap->done.wait, "&x->wait", key)`）；`percpu_ref_init(&pgmap->ref@+0x30, callback=0xffff87ff81360c20, flags=0, gfp=0xcc0)`；失败：若 `kaddr!=NULL` 写 `ERR_PTR(ret)`，清理返回。
7. 成功后 `pgmap->flags |= 2`（lazy bit）；`devmap_managed_enable_get(pgmap)`（type==3 时 `static_branch_inc`）；调用 `pgmap_array_has_entry(start_pfn)` 与 `has_entry(end_pfn)` 检查边界冲突，已存在则 `-ENOMEM`/清理；`pgmap_array_insert(&pgmap->range, pgmap)`，失败清理。
8. `track_pfn_remap(NULL, &params.pgprot, start_pfn, addr=0, size)`；失败清理 `pgmap_array_delete`。`mhp_range_allowed(range.start, size, true)`；失败 `-EINVAL` 并 `untrack_pfn`。
9. `mem_hotplug_begin()`；遍历 section：`sec = start>>27 .. end>>27`，要求 `mem_section` 存在且对应 section flags 的 bit3（`SECTION_IS_EARLY`）为 0，否则 `-EINVAL` 清理并 `mem_hotplug_done`。
10. 调用 `vendor_81072690(nid, range.start, size, &params)`（`0xffff87ff81072690`，参数 `rcx=&params`，读 `params.pgprot` 后调用 `0xffff87ff81d07a20(start, start+size, pgprot)`；对应 `arch_add_memory` 的 `init_memory_mapping` 部分，但不调用 `add_pages`）；失败清理。成功后 `mem_hotplug_done`。
11. 若 `kaddr` 非空：`*kaddr = (void *)(page_offset_base + range.start)`；返回 `lazy`。错误路径顺序：`mem_hotplug_done`（如已开始）→ `untrack_pfn` → `pgmap_array_delete` → 对已初始化的 ref 做 `percpu_ref_kill_and_confirm`/`wait_for_completion`/`percpu_ref_exit`、清 flags bit1、`devmap_managed_enable_put` → `kfree(ready)` → `xa_destroy(active)` → `kfree(lazy)`。

**时序意义**：create 结束时整段 range 在 `pgmap_array` 与 PAT 中可见，但 `pgmap_pfn_valid`/`get_dev_pagemap` 对 lazy pgmap 会额外要求对应 mem_section/subsection 已被 ensure，否则认为 pfn 无效并拒绝/回退查找。

### 6.6 `dev_pagemap_ensure_lazy`（`0xffff87ff813611f0`）

**参数**：`lazy`、`start_pfn`、`nr_pages`。返回 0 或负错误码。

**状态机**：
1. `lazy==NULL` 或 `nr_pages==0` → `-EINVAL`；`start_pfn < lazy->start_pfn`、加法溢出或 `start_pfn+nr_pages > lazy->end_pfn` → `-ERANGE`(-34)。
2. 计算首个/末个 subsection 下标 `first=(start_pfn-lazy->start_pfn)>>9`、`last=(start_pfn+nr_pages-1-lazy->start_pfn)>>9`；循环每个 idx：
   - fast path：`test_bit(idx, lazy->ready)` 已置位直接下一个；
   - `mutex_lock(&lazy->lock)` 后重查 ready；若 `lazy->dying` → 解锁返回 `-ENOENT`(-6)；
   - 检查 `xa_load(&lazy->active, idx)` 为空（非空/异常触发无效指令/BUG 路径；正常由占位 XA_ZERO_ENTRY 处理）；
   - 保存 `current->flags`，置 `current->flags |= 0x80000`；
   - `spin_lock(&lazy->active.xa_lock)` + `__xa_cmpxchg(&lazy->active, idx, NULL, XA_ZERO_ENTRY(0x406), 0xcc0)` 占位，解锁；若 `xa_is_err` 返回错误并清理；
   - 分配 `entry = kmalloc_trace(cache 0xffff87ff8234fbb8, gfp 0xdc0, 0x80008)`；失败 `-ENOMEM` 并撤销占位；
   - `entry[0] = lazy->start_pfn + idx*0x200`；`mem_hotplug_begin()`；
   - `nid = lazy->nid < 0 ? numa_mem_id() : lazy->nid`；调用 `vendor_813357f0(nid, pfn, lazy->pgmap)`（`0xffff87ff813357f0`，检查 mem_section、flags 等，为 512 页建立 vmemmap/struct page；其内部也有未修坏字节，但调用模式清楚）；失败：`mem_hotplug_done`、`kfree(entry)`、撤销占位、恢复 flags、`failures++`、解锁返回错误；
   - 成功：`zone = &NODE_DATA(nid)->node_zones[ZONE_DEVICE]`（node_data + 0x1800）；`move_pfn_range_to_zone(zone,pfn,0x200,NULL,MIGRATE_MOVABLE)`（`0xffff87ff81d09280`）；`memmap_init_zone_device(zone,pfn,0x200,lazy->pgmap)`（`0xffff87ff81d08b10`）；
   - `xa_store(&lazy->active, idx, entry, gfp=0x800)`；若 `xa_is_err` 触发 BUG 路径；
   - inline `percpu_ref_get_many(&lazy->pgmap->ref, 0x200)`：若 `ref.percpu_count_ptr & 3 == 0`，在 `gs:percpu` 计数加 0x200；否则对 `ref.data->count` 做原子加 0x200；
   - `vendor_81335ac0(pfn, 1)`（`0xffff87ff81335ac0`，设置 subsection map 位）；`mem_hotplug_done()`；恢复 `current->flags`；
   - `set_bit(idx, lazy->ready)`，`lock inc qword [lazy+0x58]`（`active_subsections++`），解锁并继续下一个 idx。
3. 全部 section 已 ready/处理完返回 0。

**失败计数**：占位/建 vmemmap/zone/初始化失败路径会清除 XA_ZERO_ENTRY 占位、恢复 flags、`failures++`、解锁并返回底层错误；`dying`/范围错误不增加 failures（早期返回）。

### 6.7 `dev_pagemap_release_lazy`（`0xffff87ff81361660`）

1. `lazy==NULL` 直接返回；若 `lazy->sysfs@+0x68` 非空：`kobject_del` + `kobject_put`，并清 `lazy->sysfs=0`。
2. `mutex_lock(&lazy->lock)`；`lazy->dying = true`；遍历 `ready` bitmap（`find_next_bit`）中置位的每个 idx：计数 `active_pages += 0x200`，原子清除 `ready` 位；解锁。
3. `percpu_ref_kill_and_confirm(&lazy->pgmap->ref@+0x30, NULL)`；若 `active_pages != 0`，inline `percpu_ref_put_many(&pgmap->ref, active_pages)`；计数归零会调用 `dev_pagemap_lazy_percpu_release` → `complete(&pgmap->done)`。`wait_for_completion(&pgmap->done)`。
4. 遍历 `active` xarray（`xa_find(&lazy->active,&idx,~0,0x80008)` / `xa_find_after`）：
   - `mem_hotplug_begin()`；`vendor_81335ac0(pfn, 0)` 清 subsection map；`erased = xa_erase(&lazy->active, idx)`，读 `pfn=*(u64*)erased`；
   - `page = vmemmap_base + pfn*0x40`；读 `page->flags`，计算 `zone = NODE_DATA(page_to_nid(page))->node_zones[page_zone_id(page)]`；`remove_pfn_range_from_zone(zone,pfn,0x200)`（`0xffff87ff81d08ff0`）；`vendor_81335b40(pfn)`；`mem_hotplug_done()`；`kfree(erased)`；`active_subsections--`；继续下一项。
5. 全部 section 回收后：`mem_hotplug_begin()`；`kernel_physical_mapping_remove(range.start, range.end+1-range.start)`（`0xffff87ff810726b0`）；`mem_hotplug_done()`；
6. `untrack_pfn(NULL, start_pfn, size, true)`（`0xffff87ff8107cd20`）；`pgmap_array_delete(&pgmap->range)`（内部含 `synchronize_rcu`）；`percpu_ref_exit(&pgmap->ref)`；`pgmap->flags &= ~2`；`devmap_managed_enable_put(pgmap)`；`xa_destroy(&lazy->active)`；`kfree(lazy->ready)`；`kfree(lazy)`。
7. 反编译边界说明：函数正确结束于 0x3618df（`call __stack_chk_fail` 前有 `ret` 路径）；0x3618e0 起是 `memfd_create`，Ghidra 因缺少函数边界把它吞入并产生垃圾分支。原始 `decompiled/c/dev_pagemap_release_lazy.c` 仅在核心逻辑部分可信，尾部应忽略；`decompiled/curated_lazy.c` 已按真实边界整理。

### 6.8 查询、验证与页释放相关函数

- `get_dev_pagemap@0x81360700`（`get_dev_pagemap(pfn,pgmap)`）：
  - 若传入 `pgmap` 非空且 `phys(pfn<<12)` 在 `pgmap->range.start..range.end` 内：非 lazy（flags bit1==0）直接返回；lazy 则先做 `lazy_pfn_live` 检查，有效返回、无效 `put_dev_pagemap(pgmap)` 后走慢路径；不在范围也 put 后慢路径。
  - 慢路径：`rcu_read_lock`; `xa_load(&pgmap_array, pfn)`；若 lazy 检查 pfn live，失败 `pgmap=NULL`；若非 lazy 或检查通过，`percpu_ref_tryget_live(&pgmap->ref)`，失败置 NULL；`rcu_read_unlock`；返回。
  - 目标扩展点：主线无 lazy pfn live 检查；目标对 flags bit1 路径强制 mem_section 存在、section bit1(SECTION_MARKED_PRESENT) 置位、非 early section 时 usage+0x10 subsection bitmap 对应 bit 置位，避免访问尚未 ensure 的 struct page。
- `pgmap_pfn_valid@0x813609d0`：若 flags bit1 先做上述 pfn/subsection 校验；随后遍历 `nr_range@0x80` 个 `range@0x88`，按 pfn 范围判断，处理 `range_id==0 && (flags&1) && pgmap` 时把 `altmap->reserve+altmap->free` 加到 pfn_first；返回 `pfn>=pfn_first`。
- `pgmap_array_insert@0x81360980`：取 range.start/end（>>12），用 `xa_store_range(&pgmap_array, start_pfn, end_pfn, pgmap, 0xcc0)`，对错误码做 `xa_err` 处理；成功返回 0。
- `pgmap_array_delete@0x81360930`：`xa_store_range(&pgmap_array, start_pfn, end_pfn, NULL, 0xcc0)`，尾部 `synchronize_rcu`（`0xffff87ff81178620`）；Ghidra 因未注入 synchronize_rcu 符号在尾部输出垃圾。
- `pgmap_array_has_entry@0x81360960`：`xa_load(&pgmap_array, pfn) != NULL`。
- `free_zone_device_page@0x81360af0`：
  - `pgmap=page->pgmap`（page+8）；检查 `pgmap->ops` 与 `ops->page_free` 非空，否则 WARN/`ud2`（指令路径含 ud2）；
  - `__mem_cgroup_uncharge(page_folio(page))`（目标额外调用 `0xffff87ff8134fec0`；主线使用 `mem_cgroup_uncharge`）；
  - `page = compound_head(page)`；清除 `page->mapping`（按 compound/tail 位处理）；调用 `ops->page_free(page)`；
  - 若 `pgmap->type == PRIVATE(1) || COHERENT(2)`：`put_dev_pagemap(pgmap)`（inline 减少 percpu/atomic ref，归零调用 release 回调）；否则 `page->_refcount@0x34 = 1`。
  - 目标 dump 中该函数部分字 zero 已修复（patch #19–#22）；反编译可读。
- `vmem_altmap_offset@0x81360ac0`：若 altmap 非空返回 `altmap->reserve@0x10 + altmap->free@0x18`，否则 0；`vmem_altmap_free@0x81360ae0`：`altmap->alloc@0x28 -= nr`。
- `devmap_managed_enable_get@0x81360910` / `_put@0x813608f0`：若 `pgmap->type==3`（FS_DAX）则对 `0xffff87ff83605c90` 处的 static key 执行 `static_branch_inc` / `static_branch_dec`；修复 NOP 后逻辑清楚。
- `zone_device_page_init@0x81360660`：主线逻辑 `WARN_ON_ONCE(!percpu_ref_tryget_live(&page->pgmap->ref)); set_page_count(page,1); lock_page(page);`；当前 dump 仍有损坏字节，反编译不可靠，仅作为对照。

### 6.9 pmem/DAX 侧 lazy 挂钩函数

- `pmem_lazy_release@0xffff87ff81873dc0`：入口 NOP+90 后 `e9 ...` 直接跳到 `dev_pagemap_release_lazy@0xffff87ff81361660`，无独立逻辑。
- `__pmem_clear_poison@0xffff87ff81873cf0`（body 0x873cf6）：
  - 若 `pmem->lazy@0x120` 非空：`pfn=(pmem->phys_addr@0 + offset)>>12`，`nr=((phys_addr+offset+len+0xfff)>>12)-pfn`，调用 `ensure_lazy`；失败直接返回错误；
  - `cleared = nvdimm_clear_poison(pmem->bb.dev（pmem+0x38 的 struct device*）, phys_addr+offset, len)`（`0xffff87ff818658e0`）；
  - 若 `cleared>0`：调用 `is_vmalloc_addr(pmem->virt_addr@0x18)`（`0xffff87ff81307ef0`，返回值实际未使用），然后 `arch_invalidate_pmem(virt_addr+offset,len)`（`0xffff87ff81077f20`）；返回 cleared。
  - Ghidra 因参数建模问题将 `nvdimm_clear_poison` 参数显示成 `in_stack_00000008`；反汇编 0x873d37 已确认 rdi=pmem->bb.dev、rsi=phys_addr+offset、edx=len。
- `pmem_dax_direct_access@0xffff87ff81874f80`：`pmem=dax_get_private(dax_dev)`；`len=__pmem_direct_access(pmem,pgoff,nr_pages,mode,kaddr,pfn)`；若 `len>0 && pfn && pmem->lazy`：`nr=min(nr_pages,len)`，`ensure_lazy(lazy, *pfn & 0xfffffffffffff, nr)`；失败返回错误码，否则返回 len。
- `pmem_pagemap_memory_failure@0xffff87ff81873d90`（fsdax `dev_pagemap_ops.memory_failure`）：
  - 作为 `pgmap` 指针接收者时 `pmem` 由 container_of 得到：`pmem->data_offset@0x8` 在 `pgmap-0x80`、`pmem->phys_addr@0` 在 `pgmap-0x88`、`dax_dev@0x78` 在 `pgmap-0x10`；
  - 计算 `offset = pfn*0x1000 - data_offset - phys_addr`、`len = nr_pages<<12`；
  - `__srcu_read_lock` (`0xffff87ff82c56750`)；检查 `dax_dev` holder_ops 存在（+0x2d8 bit0，+0x2f0 指针）；不存在返回 `-EFAULT`/`-ENOSYS` 类错误（观察值 -6/-95，反编译细节见文件）；存在则调 `dax_holder_notify_failure@0xffff87ff818787c0`，最后 `__srcu_read_unlock`。
- `pmem_recovery_write@0xffff87ff81873fc0`：`pmem=dax_get_private(dax_dev)`；若 pmem 无 badblocks 相关字段（`pmem+0x40 == 0`）走正常 `_copy_from_iter_flushcache@0xffff87ff8170dc00`；若存在坏块状态则 `badblocks_check`，命中坏块时要求 addr/page 对齐，计算 `pmem_off=PFN_PHYS(pgoff)+data_offset` 调 `__pmem_clear_poison`，`cleared<0` 或 `0<cleared<len` 返回 0，成功 `badblocks_clear`/必要时 `kernfs_notify` 后 `copy_from_iter_flushcache`。Ghidra 输出较乱，以上由反汇编核对。
- `pmem_dax_zero_page_range@0xffff87ff818742b0`：属于 dax_operations 但未发现直接 lazy 逻辑（未在本报告展开）；`nd_pmem_notify@0xffff87ff81873dd0` 是 driver notifier（非 dax_operations），事件 0/1 走 poison/region 刷新，其他事件打印错误；不属于 lazy 核心。

## 7. 状态机、并发与生命周期汇总

| 阶段 | `pgmap->flags bit1` | `lazy->dying` | `ready`/`active` | `pgmap->ref` | 说明 |
|---|---|---|---|---|---|
| create 前 | 0 | - | 无 | 未初始化 | pgmap range/type/nr_range 由 pmem 填充 |
| create 成功 | 1 | 0 | ready 全 0，active 空 | 初始为 percpu live | pgmap_array/PAT/direct-map 建立，sysfs 未建 |
| ensure 进行 | 1 | 0 | `__xa_cmpxchg` 占位 XA_ZERO_ENTRY；成功后 ready+active | 每 512 页 +1（percpu） | mutex 串行；失败清占位、failures++ |
| ensure 完成 | 1 | 0 | ready bit=1，active entry[0]=pfn | 累计 | `active_subsections++` |
| release 开始 | 1 | 置 1 | 清 ready，计算 active_pages | kill 并 put_many | 新 ensure 在 mutex 后返回 -ENOENT |
| completion | 1 | 1 | active 仍待拆 | 计数归零→回调 complete | `wait_for_completion` |
| 清理完成 | 清 0 | 1 | active/ready/lazy 释放 | exit | pgmap_array/PAT/direct-map/static key 撤销 |

- **并发**：ensure 用 per-lazy `mutex` 串行化每个 subsection 的映射/初始化；fast path 仅用 `test_bit` 检查 ready；xarray 锁保护 `active` 的 reserve/store/erase；`dying` 在 mutex 下检查，但 release 设置 `dying` 前需先获取同一 mutex，因此与 ensure 的竞争有序。
- **引用计数**：ensure 成功为每个 subsection 取 512 个 `pgmap->ref` 引用；release 汇总 ready 中活跃 section 数，调用 `percpu_ref_put_many`，因为每个 active section 都已被 ensure 取过 512 个引用（正好抵消）；随后等待 completion。
- **错误恢复**：create 失败按资源已建立顺序逆序回滚（direct map/PAT/pgmap_array/refs/flags/static key/ready/xarray/lazy）；ensure 失败仅撤销当前 subsection 的占位并增加 failures；release 容忍部分 active 差异。

## 8. 关键常量、规则与实现疑点

### 8.1 常量/过滤规则

- 页大小 0x1000；section 粒度 512 页=0x200 页=2MB；`nr_subsections = (end_pfn-start_pfn)>>9`。
- 范围对齐要求：`start_pfn & 0x1ff == 0` 且 `(end_pfn-start_pfn) & 0x1ff == 0`；物理地址要求 2MB 对齐。
- `pgmap->type==3`（FS_DAX）、`nr_range==1`、`vmemmap_shift==0`、`!(flags&1)`；`region_intersects(...,0x200,0)==1`。
- `nd_region->flags &= 0x20` 位为 lazy 选择位（推论名称 `ND_REGION_LAZY_PAGEMAP`）；dump 中 `virtio_pmem_probe` 在 bool 参数为 1 时置位。
- `pgmap->flags |= 2` 为 lazy 有效位（本文称 `PGMAP_FL_LAZY`）；`get_dev_pagemap`/`pgmap_pfn_valid` 都以 bit1 区分是否需要 subsection 存在性校验。
- `mem_section` flags bit1（`SECTION_MARKED_PRESENT`，值 2）与 bit3（`SECTION_IS_EARLY`，值 8）；subsection map bit 由 `vendor_81335ac0(pfn,1/0)` 设置/清除，校验位号 `(pfn>>9)&0x3f`。
- `current->flags` 中 0x80000 位在 ensure 的 xarray 占位/分配阶段临时置位并恢复（反汇编事实；不臆断内核宏名）。
- GFP 值：0xdc0（GFP_KERNEL 类，含 zero 语义，kmalloc 清零）、0xcc0（GFP_KERNEL）、0x800（xarray store 无阻塞类标志）；缓存指针：lazy 0xffff87ff8234fbd8，entry 0xffff87ff8234fbb8，sysfs 0xffff87ff8234fba8。
- 统计值：`total=nr_subsections`，`active_subsections`，`active_bytes=active_subsections<<15`，`failures`。属性 mode 0x124（0444）。

### 8.2 `active_bytes` 口径不一致（重要发现）

- `ensure_lazy` 的 subsection 定义为 512 页 = 2MB；`active_subsections` 每成功 ensure 一个 subsection 加 1；而 `stat_show` 对 `active_bytes` 执行 `active_subsections << 15`，即每 section 只计 32768 字节。两者相差 64 倍（2MB/32KB=64）。
- 这不是 dump 损坏导致：`stat_show` 的指令 `shl rdx,0xf`（0xffff87ff81360c95）和 `ensure_lazy` 的 `>>9`/`0x200` 都在修复后的反汇编中直接可见。最可能原因是厂商将每 section 字节数误写为 32KB（或沿用了 8 页粒度常量），导致用户态 `active_bytes` 系统性偏小 64 倍；报告按实际观测记录，建议用内核源码/运行时 sysfs 反推确认。

## 9. 安全影响与风险点

- **内核攻击面**：lazy 机制直接操作 `struct page`/vmemmap/`ZONE_DEVICE`、`mem_section`、`pgmap_array` 与 `percpu_ref`；`ensure_lazy` 的输入来自文件系统 DAX 访问的 pfn 范围。若调用者传入非法/未对齐 pfn，范围检查会返回 `-ERANGE`；`pgmap_pfn_valid`/`get_dev_pagemap` 对 lazy pfn 增加 section/subsection 校验，避免访问尚未 ensure 的 struct page。
- **统计接口可读性**：`/sys/kernel/lazy_pagemap/<disk>/...` 为 0444 全局只读，不暴露地址/内容，但会暴露 pmem lazy 映射进度与失败计数（信息泄露面很小）；未发现可写 attr，因此不能从 sysfs 触发 release/状态修改。
- **rootfs 可用性**：本环境根盘是 DAX pmem，ensure 失败（vmemmap 分配/热插拔/zone 初始化失败）会直接让 DAX 访问返回错误；`failures` 计数可观测。若 ensure 处理超大/跨界访问，可能产生首次访问抖动或失败放大。
- **并发/生命周期**：`dying` + mutex + `percpu_ref_kill_and_confirm` + `wait_for_completion` 的顺序防止 release 与 ensure 并发写 vmemmap；若 `release_lazy` 未能看到某 ready section（例如异常清理路径），可能遗留引用或过早释放，需依赖锁和 bitmap 不变量。当前静态分析未见明显双重释放路径，但无法排除运行时错误路径交互。
- **同地址复用**：全局 parent 指针地址 `0xffff87ff83605cb0` 同时用于 lockdep key 参数；虽然 lockdep 只使用键地址，但这种布局依赖编译器/源码实现，若未来锁验证或初始化改动改变键生命周期，需要复核。
- **信息/符号暴露**：模块字符串和 sysfs 名称向用户态暴露厂商自定义 `dev_pagemap_lazy` 机制名称与缓存行统计，非漏洞，但增加了攻击者定位厂商扩展的概率。
- 本报告只做静态行为分析与字节修复，不构成漏洞可利用性结论；未提供/执行任何攻击载荷。

## 10. dump 损坏、修复规则、补丁清单与置信度

### 10.1 损坏规则与修复规则（基于本组验证）

1. **零化 NOP/填充**：at 16B 对齐函数入口常见 `0f 1f 44 00 00 90`，坏点帧可能变成 `00 1f 44 00 00 90`（首字节 `0f`→`00`）或 `0f 1f 44 00 00 00`（第二个 `90`→`00`）；也有 2 字节 `66 90` 变成 `00 90`。修复为 `0f` / `90` / `66`；依据是 16B 对齐入口常见 NOP 模式 + 附近指令流。
2. **NOP 后的指令首字节被零化**：如 `0f 1f 44 00 00 90 48 85 ...` 变成 `... 00 48 ...`；`48 89`、`48 8b`、`49 89`、`41 57`、`e8` 调用、`ba`/`b8` 立即数前缀、`f6`/`a8` test、`75`/`0f 84` 分支等都可能首字节/前缀被置 0；修复值取自后续字节形成的合法指令（`48/49/41/44/4c/4d`、`e8`、`ba`、`f6`、`75`、`31` 等）。
3. **RIP-relative/立即数中的复制错误**：如 `0x360cff` 原 `ba 48 00 48 00`（`mov edx,0x48` 应为 `ba 48 00 00 00`），第三字节 `48` 是两字节前值的复制，改回 `00`；这类“读出字节等于真值两字节前”的模式在 lead 的 28465 差异统计中占多数。
4. **不删字节/不移位**：所有补丁均验证长度、文件和 VA 不变，逐条校验原字节后只替换指定 offset（重建工作副本的脚本已随大型中间产物清理）。禁止基于局部模式全局批量删除 0x00。
5. **置信度定义**：`high` = 有多重证据（后续指令流自洽、目标地址/符号、RIP 目标、16B 对齐、调用约定匹配）；`medium-high` = 指令流强自洽但依赖复制模式推断（如 #26 的 `48`→`00`）。

### 10.2 补丁清单（共 63 条，全部为原位单字节替换）

| # | VA (runtime) | file offset | old→new | 置信度 | 依据/原因 |
|---|---|---|---|---|---|
| 1 | `0xffff87ff8135fcc5` | `35fcc5` | `00`→`90` | high | NOP+90 |
| 2 | `0xffff87ff8135fcd5` | `35fcd5` | `00`→`90` | high | dev_pagemap_percpu_release NOP+90 第6字节被零化 |
| 3 | `0xffff87ff8135fd40` | `35fd40` | `00`→`0f` | high | NOP 0f1f440000 首字节被零化 |
| 4 | `0xffff87ff8135fff0` | `35fff0` | `00`→`0f` | high | NOP 首字节被零化 |
| 5 | `0xffff87ff81360605` | `360605` | `00`→`90` | high | NOP+90 后的 90 被零化 (function 0x360600) |
| 6 | `0xffff87ff81360665` | `360665` | `00`→`90` | high | NOP+90 (function 0x360660) |
| 7 | `0xffff87ff81360721` | `360721` | `00`→`72` | high | jb 0x360730 (phys < range.start -> put_dev_pagemap) 的操作码首字节被零化 |
| 8 | `0xffff87ff8136072a` | `36072a` | `00`→`0f` | high | jae 0x360811 (phys <= range.end -> 检查 lazy flags) 的 0F 前缀被零化 |
| 9 | `0xffff87ff813607a1` | `3607a1` | `00`→`48` | high | mov rcx,[rip+mem_section] 的 REX.W 前缀被零化 (48 8b 0d ...) |
| 10 | `0xffff87ff813607c5` | `3607c5` | `00`→`83` | high | and eax,0x7f (section index) 的操作码被零化 (83 e0 7f) |
| 11 | `0xffff87ff813607e3` | `3607e3` | `00`→`a8` | high | test al,8 (mem_section flags bit3 SECTION_IS_EARLY) 的操作码被零化 (a8 08) |
| 12 | `0xffff87ff8136080c` | `36080c` | `00`→`e9` | high | jmp 0x36076f (lazy lookup valid -> percpu_ref_tryget_live 快路径) 的操作码被零化 |
| 13 | `0xffff87ff81360915` | `360915` | `00`→`90` | high | NOP+90 (function 0x360910) |
| 14 | `0xffff87ff81360935` | `360935` | `00`→`90` | high | NOP+90 (function 0x360930) |
| 15 | `0xffff87ff81360943` | `360943` | `00`→`31` | high | xor ecx,ecx: 31 c9 被零化为 00 c9 (xa_store_range 的 NULL 参数) |
| 16 | `0xffff87ff813609d5` | `3609d5` | `00`→`90` | high | NOP+90 (function 0x3609d0) |
| 17 | `0xffff87ff813609f3` | `3609f3` | `00`→`49` | high | lea rdx,[r9+0x88]: 49 8d 91 ... 首字节被零化 |
| 18 | `0xffff87ff81360ae5` | `360ae5` | `00`→`90` | high | NOP+90 (function 0x360ae0) |
| 19 | `0xffff87ff81360af0` | `360af0` | `00`→`0f` | high | NOP 首字节 (free_zone_device_page) |
| 20 | `0xffff87ff81360b1b` | `360b1b` | `00`→`66` | high | 66 90 (2字节 nop/static branch) 首字节被零化为 00 90 |
| 21 | `0xffff87ff81360b74` | `360b74` | `00`→`5b` | high | pop rbx: 5b c3 被零化为 00 c3 |
| 22 | `0xffff87ff81360ba4` | `360ba4` | `00`→`75` | high | jnz rel8 0x92 -> 0x360b38: 75 92 被零化为 00 92 |
| 23 | `0xffff87ff81360c25` | `360c25` | `00`→`90` | high | NOP+90 (percpu release 回调) |
| 24 | `0xffff87ff81360ccf` | `360ccf` | `00`→`48` | high | cmp qword [rip+disp],0: 48 83 3d ... 被零化 |
| 25 | `0xffff87ff81360cdd` | `360cdd` | `00`→`41` | high | push r12: 41 54 被零化 |
| 26 | `0xffff87ff81360cff` | `360cff` | `48`→`00` | medium-high | mov edx,0x48 (kzalloc size 0x48): ba 48 00 48 00 -> ba 48 00 00 00；0x48 是 2 字节前字节被复制 |
| 27 | `0xffff87ff81360da2` | `360da2` | `00`→`4c` | high | mov r12,[rdi+0x88] (4c 8b a7 88 00 00 00) |
| 28 | `0xffff87ff81360df3` | `360df3` | `00`→`48` | high | add rsp,0x40 (48 83 c4 40) |
| 29 | `0xffff87ff81360e1c` | `360e1c` | `00`→`e8` | high | call 0xffff87ff812dbff0 (kmalloc_trace); e8 cf b1 f7 ff |
| 30 | `0xffff87ff81360e2d` | `360e2d` | `00`→`49` | high | shr r13,9 (49 c1 ed 09) nr_subsections |
| 31 | `0xffff87ff81360e96` | `360e96` | `00`→`48` | high | movabs rdi,0x8000000000000163 (PAGE_KERNEL); or/and cc_mkdec 调用前首字节零化 |
| 32 | `0xffff87ff81360f29` | `360f29` | `00`→`f7` | high | test edi,0x1fffff (2MB 对齐检查, f7 c7 ff ff 1f 00) 首字节零化 |
| 33 | `0xffff87ff81360f38` | `360f38` | `00`→`48` | high | lea rsi,[rax+1] 首字节零化 |
| 34 | `0xffff87ff81360f8c` | `360f8c` | `00`→`48` | high | mov [rsp+8],rax 保存 range.start 首字节零化 |
| 35 | `0xffff87ff81361033` | `361033` | `00`→`48` | high | mov rax,[rbx+0x90] 读取 range.end 首字节零化 |
| 36 | `0xffff87ff81361053` | `361053` | `00`→`e8` | high | call 0xffff87ff8107cbe0 (track_pfn_remap) e8 首字节零化 |
| 37 | `0xffff87ff81361069` | `361069` | `00`→`ba` | high | mov edx,1 (mhp_range_allowed need_mapping 标志) ba 首字节零化 |
| 38 | `0xffff87ff8136107a` | `36107a` | `00`→`48` | high | lea rsi,[rax+1] 首字节零化 |
| 39 | `0xffff87ff813610b9` | `3610b9` | `00`→`48` | high | test rcx,rcx (48 85 c9) 首字节零化 |
| 40 | `0xffff87ff813610c2` | `3610c2` | `00`→`48` | high | mov rax,rbp (48 89 e8) 首字节零化 |
| 41 | `0xffff87ff813610e9` | `3610e9` | `00`→`f6` | high | test byte [rax],8 (early_section 位检查) 首字节零化 |
| 42 | `0xffff87ff8136110d` | `36110d` | `00`→`31` | high | xor edi,edi (untrack_pfn 第一参数 vma=NULL) 首字节零化 |
| 43 | `0xffff87ff813611e2` | `3611e2` | `00`→`48` | high | mov rbx,rax (保存 vmemmap struct page 起始地址) REX 前缀零化 |
| 44 | `0xffff87ff813611f5` | `3611f5` | `00`→`90` | high | NOP+90 (ensure_lazy) |
| 45 | `0xffff87ff81361208` | `361208` | `00`→`41` | high | push r15 (41 57) 首字节零化 |
| 46 | `0xffff87ff8136122f` | `36122f` | `00`→`48` | high | cmp qword [rdi+0x10],rdx (48 39 57 10) 首字节零化 |
| 47 | `0xffff87ff8136125f` | `36125f` | `00`→`48` | high | mov [rsp+0x18],rcx (48 89 4c 24 18) 保存 current |
| 48 | `0xffff87ff81361288` | `361288` | `00`→`44` | high | mov ecx,r15d (44 89 f9) 子节位号 |
| 49 | `0xffff87ff81361297` | `361297` | `00`→`4d` | high | lea r12,[r14+0x38] (&lazy->lock) 首字节零化 |
| 50 | `0xffff87ff813613c8` | `3613c8` | `00`→`89` | high | mov [rsp+0x10],eax 保存 add_pages 返回错误码 |
| 51 | `0xffff87ff81361469` | `361469` | `00`→`49` | high | mov r15,rax (49 89 c7) 首字节被零化; 循环尾 jmp 0x36126a |
| 52 | `0xffff87ff813614a1` | `3614a1` | `00`→`31` | high | xor ecx,ecx: 31 c9 被零化为 00 c9 (altmap=NULL) |
| 53 | `0xffff87ff81361500` | `361500` | `00`→`49` | high | mov rdx,[r14] (lazy->pgmap): 49 8b 16 首字节被零化，与 0x3618a4 同模式 |
| 54 | `0xffff87ff81361517` | `361517` | `00`→`48` | high | mov rdi,[rsp+0x10] (48 8b 7c 24 10) 的 REX 前缀被零化 |
| 55 | `0xffff87ff81361521` | `361521` | `00`→`e8` | high | call 0xffff87ff81335ac0 (fill_subsection_map bit set): e8 9a 45 fd ff 首字节被零化 |
| 56 | `0xffff87ff813615e7` | `3615e7` | `00`→`e8` | high | call 0xffff87ff81d08ff0 (remove_pfn_range_from_zone): e8 04 7a 9a 00 首字节被零化 |
| 57 | `0xffff87ff813616ae` | `3616ae` | `00`→`49` | high | lea rbp,[r14+0x38] (&lazy->lock) 首字节零化 |
| 58 | `0xffff87ff813617bd` | `3617bd` | `00`→`e8` | high | call 0xffff87ff81d08ff0 (remove_pfn_range_from_zone) e8 首字节零化 |
| 59 | `0xffff87ff8136180f` | `36180f` | `00`→`48` | high | mov rdi,[rbp+0x88] (pgmap->range.start) 首字节零化 |
| 60 | `0xffff87ff8136182e` | `36182e` | `00`→`48` | high | mov rsi,[rbp+0x88] (pgmap->range.start) 首字节零化 |
| 61 | `0xffff87ff8136183c` | `36183c` | `00`→`48` | high | lea rdx,[rax+1] (range.end+1) 首字节零化 |
| 62 | `0xffff87ff81874735` | `874735` | `00`→`90` | high | pmem_attach_disk 16B 对齐入口 NOP 后 90 被零化 (0f 1f 44 00 00 00 55 -> 0f 1f 44 00 00 90 55) |
| 63 | `0xffff87ff81874a2f` | `874a2f` | `00`→`48` | high | pmem_attach_disk 读取 dax_ops 的 lea rsi 的 REX.W 前缀 0x48 被零化，目标为 dax_operations@0xffff87ff8231f340；修复后可确认 alloc_dax(pmem,&pmem_dax_ops) |

补丁清单文件：`artifacts/patches.json`（本表源数据）、`artifacts/patches.csv`（便于表格处理）。

### 10.3 修复后的效果与仍未解决/不确定的地方

- 修复后 `create_lazy`、`ensure_lazy`、`add_lazy_stats`、`stat_show`、`get_dev_pagemap`、`pgmap_pfn_valid`、`free_zone_device_page`、`pmem_pagemap_memory_failure`、`pmem_dax_direct_access` 等反编译可读；核心 lazy 分支（pmem_attach_disk 0x874b0e–0x874d64）与 release_lazy 主路径可核对。
- **未恢复代码**：`dev_pagemap_lazy_sysfs_init` 位于 `.init.text` 读失败 hole（0x1e00000/0x1f00000/0x2300000/0x2400000 等整块缺失），无法从本 dump 恢复指令/地址；其函数名、存在性来自干净 BTF，行为根据全局 sysfs 指针、字符串与 ktype 推断。
- **仍有损坏但非 lazy 核心**：`memremap_pages@0x8135fff0`、`memunmap_pages@0x8135fd40`、`zone_device_page_init@0x81360660` 多处未修，反编译不可靠；`pmem_attach_disk` 的部分错误/非 lazy 分支、`nd_pmem_notify@0x81873dd0`、内核其他大量函数也有 0x00 坏点；未穷尽修复。
- **反编译边界瑕疵**：`release_lazy` 尾部吞入 `memfd_create`（真实结束 0x3618df）；`sysfs_release`/`pgmap_array_delete` 的 Ghidra 输出因 tail jmp/缺符号产生垃圾（语义已由 disasm 确认）；`__pmem_clear_poison` Ghidra 参数显示错误；`pmem_recovery_write` 输出较乱；以上在 `curated_lazy.c` 与报告中已人工校正并注明。
- **无法确认的源码级名称/常量**：`virtio_pmem.lazy_pagemap` 之外的自定义常量名称（`ND_REGION_LAZY_PAGEMAP`/`PGMAP_FL_LAZY`）为分析用名称；`active_bytes` 的 0x0f shift 是否为 bug 需源码/运行时确认；global parent 地址复用为 lockdep key 的源码意图无法单独确认。

## 11. 反编译质量与产物说明

- `decompiled/c/*.c`（23 个）：使用分析用合成 ELF 的 rizin + rz-ghidra 原始输出，文件头标注 `### name @ entry`。质量分级：
  - 可读/可直接参考：`dev_pagemap_create_lazy.c`、`dev_pagemap_ensure_lazy.c`、`dev_pagemap_add_lazy_stats.c`、`dev_pagemap_lazy_stat_show.c`、`get_dev_pagemap.c`、`pgmap_pfn_valid.c`、`free_zone_device_page.c`、`pmem_pagemap_memory_failure.c`、`pmem_dax_direct_access.c`、`devm_memremap_pages.c`、`pgmap_array_has_entry.c`、`pgmap_array_insert.c`、`__pmem_clear_poison.c`；
  - 需人工裁剪/校正：`dev_pagemap_release_lazy.c`（尾部吞入 memfd_create）、`dev_pagemap_lazy_sysfs_release.c`（tiny tail jmp 被内联成大量垃圾）、`pgmap_array_delete.c`（尾部 synchronize_rcu 缺符号）、`pmem_lazy_release.c`（tail jmp 与 release 重复/垃圾）、`pmem_recovery_write.c`（栈/分支噪声）；
  - 不可靠（非核心/未修完）：`memremap_pages.c`、`memunmap_pages.c`、`zone_device_page_init.c`、`dev_pagemap_lazy_percpu_release.c`/`dev_pagemap_percpu_release.c`（`complete` 被内联成 spin/list/wake，但语义为 complete）。
- `decompiled/curated_lazy.c`：人工整理的行为级伪代码（非原始源码），覆盖 sysfs/统计、create/ensure/release、查询校验、free page、pmem/dax 集成与普通 devm 路径对照；用于报告主体阅读，精确字节以 `artifacts/patches.json` 和原始反汇编为准。
- `dev_pagemap_lazy_sysfs_init` 无 `.c` 文件（代码缺失，仅报告说明）。

## 12. 关键证据索引（函数/符号）

| 函数/BTF 名称 | 运行时 VA | 备注 |
|---|---|---|
| `dev_pagemap_lazy_sysfs_init` | 未恢复 | `.init.text` hole，仅 BTF/数据推断 |
| `dev_pagemap_add_lazy_stats` | `0xffff87ff81360cc0` | BTF 114389 |
| `dev_pagemap_lazy_stat_show` | `0xffff87ff81360c30` | BTF 114398 |
| `dev_pagemap_lazy_sysfs_release` | `0xffff87ff81360c10` | BTF 114397 |
| `dev_pagemap_lazy_percpu_release` | `0xffff87ff81360c20` | BTF 114396 |
| `dev_pagemap_percpu_release` | `0xffff87ff8135fcd0` | BTF 98916，普通路径回调 |
| `dev_pagemap_create_lazy` | `0xffff87ff81360d80` | BTF 114395 |
| `dev_pagemap_ensure_lazy` | `0xffff87ff813611f0` | BTF 114393 |
| `dev_pagemap_release_lazy` | `0xffff87ff81361660` | BTF 114391 |
| `pmem_lazy_release` | `0xffff87ff81873dc0` | BTF 20458 |
| `pmem_pagemap_memory_failure` | `0xffff87ff81873d90` | fsdax ops.memory_failure |
| `pmem_dax_direct_access` | `0xffff87ff81874f80` | dax_operations.direct_access |
| `pmem_recovery_write` | `0xffff87ff81873fc0` | dax_operations.recovery_write |
| `__pmem_clear_poison` | `0xffff87ff81873cf0` (body 0x873cf6) | recover/poison 路径 |
| `pmem_attach_disk` | `0xffff87ff81874730` | 集成点 |
| `nd_pmem_notify` | `0xffff87ff81873dd0` | 非 lazy ops（勿与 dax_ops 混淆） |
| `devm_memremap_pages` | `0xffff87ff81360600` | 普通路径入口 |
| `memremap_pages` / `memunmap_pages` | `0xffff87ff8135fff0` / `0xffff87ff8135fd40` | 仍多损坏 |
| `devm_memremap_pages_release` | `0xffff87ff8135ffe0` | devm action |
| `get_dev_pagemap` | `0xffff87ff81360700` | |
| `pgmap_pfn_valid` | `0xffff87ff813609d0` | |
| `pgmap_array_insert` / `delete` / `has_entry` | `0xffff87ff81360980` / `0xffff87ff81360930` / `0xffff87ff81360960` | |
| `free_zone_device_page` | `0xffff87ff81360af0` | |
| `vmem_altmap_offset` / `vmem_altmap_free` | `0xffff87ff81360ac0` / `0xffff87ff81360ae0` | |
| `zone_device_page_init` | `0xffff87ff81360660` | 对照，未修完 |
| `virtio_pmem_probe` / `remove` | `0xffff87ff81877990` / `0xffff87ff81877950` | driver table @file 0x1c56600 |
| `devmap_managed_enable_get` / `put` | `0xffff87ff81360910` / `0xffff87ff813608f0` | FS_DAX static key |
| helpers | `track_pfn_remap 0xffff87ff8107cbe0`, `untrack_pfn 0xffff87ff8107cd20`, `kernel_physical_mapping_remove 0xffff87ff810726b0`, `vendor_81072690 0xffff87ff81072690`, `move_pfn_range_to_zone 0xffff87ff81d09280`, `memmap_init_zone_device 0xffff87ff81d08b10`, `remove_pfn_range_from_zone 0xffff87ff81d08ff0`, `is_vmalloc_addr 0xffff87ff81307ef0`, `mem_hotplug_begin 0xffff87ff8131abf0`, `mem_hotplug_done 0xffff87ff8131ac10`, `mhp_range_allowed 0xffff87ff8131b200`, `vendor_813357f0 0xffff87ff813357f0`, `vendor_81335ac0 0xffff87ff81335ac0`, `vendor_81335b40 0xffff87ff81335b40` | 通过反汇编/调用模式识别，部分仍含坏字节 |

## 13. 产物与可复现命令

输出目录：`target_dump/analysis/devpagemap/{scripts,decompiled,artifacts}/` 以及本目录的 `REPORT.md`、`DEVPAGEMAP_LAZY_PORT.md`。

- `artifacts/patches.json` / `artifacts/patches.csv`：63 条补丁（VA、file offset、old/new、reason、confidence）。
- `decompiled/c/*.c`：23 个关键函数的原始 rz-ghidra 反编译输出。
- `decompiled/curated_lazy.c`：人工整理的行为级伪代码。
- `scripts/btf_detail.py`、`scripts/parse_btf.py`：基于 `target_dump/btf_sysfs.bin` 的 BTF 类型/函数查询辅助脚本。
- `scripts/find_refs.py`、`scripts/find_rip.c`、`scripts/xrefscan.c`：在原始 dump 中检索字符串/指针引用的辅助工具；Python 脚本按 `__file__` 定位输入，C 工具默认从仓库根目录读取 `target_dump/kimage.full.bin`。
- 当前镜像输入未修改：`target_dump/kimage.full.bin`（sha256 `e26367b3bf3bc20ff7ad560537ec03bff2c68fa7bdf0b1badb00664baf54c65c`）；本报告的补丁溯源基于旧 `direct.bin`（sha256 `542a22375f70b02e7fcb2fad0a5d48e63e86bb45dcdc1120a7fc97727089af14`，已删除，偏移同源）；干净 BTF `target_dump/btf_sysfs.bin`（sha256 `72854f4a819efb402b74093078dfeca8bfa2f85d8593541fbcf76db348200158`）。
- 说明：修复后的工作副本 `direct_lazy_work.bin`（sha256 `47c303021df0725def35cce2d5643bee5a260a4d51fb543d30a2a8d05bcd286a`）、用于反编译的合成 ELF `lazy_synth.elf`（sha256 `9db3e4f35c71ff756d3a6a021fbb6cafc7d82deba6e705ada05d4cc1bcf4e4ca`，9638 符号）以及原 `_work/` 下构建脚本、日志等大型中间产物已清理；需要重建时可依据 `artifacts/patches.json` 与上述输入自行还原。

可复现命令（在工作目录 `/home/zzx/projects/kata-kernel-dump`）：

```bash
cd /home/zzx/projects/kata-kernel-dump
# 1) 查询 BTF 类型/函数信息（读取 target_dump/btf_sysfs.bin）
python3 target_dump/analysis/devpagemap/scripts/parse_btf.py
python3 target_dump/analysis/devpagemap/scripts/btf_detail.py
# 2) 在原始 dump 中检索字符串/指针引用（读取 target_dump/kimage.full.bin）
python3 target_dump/analysis/devpagemap/scripts/find_refs.py
# 3) C 检索辅助工具需在仓库根目录编译运行
gcc -O2 -o /tmp/find_rip target_dump/analysis/devpagemap/scripts/find_rip.c && /tmp/find_rip
gcc -O2 -o /tmp/xrefscan target_dump/analysis/devpagemap/scripts/xrefscan.c && \
  /tmp/xrefscan 0xffff87ff81360d80
# 4) 在原始 dump 上反汇编示例（raw 文件需指定运行时基址）：
rizin -q -e scr.color=0 -a x86 -b 64 -m 0xffff87ff81000000 \
  -c 's 0xffff87ff81360d80; pd 120' target_dump/kimage.full.bin
```

> 说明：本报告中的 `decompiled/c/*.c` 为 Ghidra 插件原始输出，含少量反编译噪声/边界瑕疵；阅读时优先采用 `decompiled/curated_lazy.c` 与对应地址的反汇编交叉验证。
