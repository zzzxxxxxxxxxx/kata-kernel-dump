# fmmap / virtio_fmmap 模块行为分析与损坏字节修复报告

分析对象：`6.6.95.bck.4-rc6-amd64`（GCC 12.2.0）内核配套厂商模块 `fmmap` 与 `virtio_fmmap`。
原始 dump 位于 `target_dump/modules/extracted/`，本报告所有修改仅写入 `target_dump/analysis/fmmap/artifacts/fixed/`，未修改原始文件。
内核侧 `dev_pagemap_lazy` 由其他 agent 负责，本报告只从模块侧说明可观察到的交互接口。

## 0. 结论摘要

- `fmmap` 是一个杂项设备 `/dev/fmmap`（minor 123）加一个全局可替换后端表的内核框架。它把调用进程（或指定进程）通过 `get_user_pages(..., FOLL_WRITE|FOLL_FORCE)` 钉住的用户页，以 `_PAGE_SPECIAL` 特殊 PTE 的方式重映射到另一个进程的匿名共享 VMA 中，并提供按 VMA 粒度删除/失效的回调。
- 它通过 GPL 导出符号 `fmmap_reg_ops` 暴露全局函数表 `mmap_reg_ops`（VA `0xffffffffc0204260`），默认实现用 IDA 分配 16 位编号并拼上当前进程 `group_leader` 指针低 48 位，生成给用户态的 `mmid`。`virtio_fmmap` 在 probe 成功后把该表替换为自己的 `virtio_fmmap_reg` / `virtio_fmmap_unreg`，从而把注册/重映射元数据和 PFN 数组发给 virtio 设备。
- `virtio_fmmap` 是一个自定义 virtio 驱动（`virtio_device_id.device=0x32`，名称 `virtio_fmmap` / 队列名 `virtio-fmmap`）：probe 时申请一个 26 字节请求缓冲区、创建一个 virtqueue、安装 `fmmap_reg_ops`、打印 `virtio_fmmap: ready!`，然后执行 `virtio_device_ready`；退出时 reset/del_vqs 并注销 virtio 驱动。
- 从模块侧可见的 `dev_pagemap_lazy` 关系是间接的：fmmap 没有直接调用任何 `dev_pagemap_lazy` 函数；它在释放被钉住页面时识别 `ZONE_DEVICE`（zone_type==4），走 `__put_devmap_managed_page_refs(page, 1)`，并通过 `find_special_page`/`_PAGE_SPECIAL` 把设备页暴露给用户 VMA。virtio 后端则把页的 PFN 数组交给 virtio 主机侧。
- 发现多处可靠性/安全缺陷：`mmid` 泄露内核 `group_leader`（task_struct）低 48 位；`find_tg_by_mmid` 会把另一个线程组的 helper 指针写到当前线程组的 `tg+0x68`（跨线程组 helper 混用）；`fmmap_apply_pte` 在判空前解引用 `vm_private_data`；`fmmap_register_node` 在注册回调或 put_user 失败后可能返回残留寄存器值而非错误码；`fmmap_unregister_node` 对无效 mmid 不做空指针检查；virtio 的 `reg/unreg` 在原始自旋锁内睡眠等待，且卸载 virtio_fmmap 时不会恢复 `mmap_reg_ops`，会留下悬空函数表指针。
- dump 共定位并修复 18 个单字节 0x00 损坏点：fmmap.data 2、fmmap.rodata 9、virtio_fmmap.text 3、virtio_fmmap.data 4；fmmap.text、fmmap.ro_ai、virtio_fmmap.rodata 未发现需要修复的字节。所有补丁均为同 VA 单字节替换，没有增删字节或地址平移。

## 1. 输入与产物

输入：
- `target_dump/modules/extracted/fmmap.{text,data,rodata,ro_ai}.bin`，text VA `0xffffffffc0201000`，data `0xffffffffc0204000`，rodata `0xffffffffc0206000`，ro_ai `0xffffffffc0208000`，module struct `0xffffffffc0204300`。
- `target_dump/modules/extracted/virtio_fmmap.{text,data,rodata}.bin`，text VA `0xffffffffc020f000`，data `0xffffffffc0211000`，rodata `0xffffffffc0213000`，module struct `0xffffffffc0211140`。
- 目标干净内核 BTF：`target_dump/btf_sysfs.bin`。

本目录核心产物：
- `artifacts/fixed/`：修复后的模块段副本（`fmmap.text/data/rodata/ro_ai.bin`，`virtio_fmmap.text/data/rodata.bin`）。
- `artifacts/patches.tsv`、`artifacts/patches.json`：18 条补丁清单（VA、原字节、新字节、原因、置信度）。
- `artifacts/fmmap_fixed_synth.elf`、`artifacts/virtio_fmmap_fixed_synth.elf`：按模块自身 `core_kallsyms` 符号表重建的合成 ELF（text 段 st_size>0 的符号已提升为 FUNC）。
- `decompiled/fmmap_fixed_decomp.c`、`decompiled/virtio_fmmap_fixed_decomp.c`、`decompiled/decomp/`：rz-ghidra 反编译结果；`decompiled/*_fixed_disasm.txt`：反汇编。

## 2. 损坏字节修复

### 2.1 判定规则

本次 dump 的错误是**原位字节替换**（大量为 0x00 化），不存在字节删除/插入或地址平移，因此所有修复都是同一 VA 上的单字节替换。具体按以下证据链逐处确认：

1. **指令流自洽**：把可疑 0x00 还原为候选字节后，`push/pop` 配对、REX 前缀完整性、指令立即数、调用参数个数（尤其 virtqueue 的 gfp/长度参数）必须成立，而不是依赖全局删除/插入。
2. **指针/重定位目标合法**：数据中指向字符串、函数、`modinfo`、`__ksymtab`、bug_table 文件路径的指针，其目标必须是模块内已映射地址且内容符合预期（字符串首字符、缩进结构等）。
3. **链表自洽**：模块链表与 fmmap 全局线程组链表要求 `next->prev == head`、`head->next == head`；损坏时 one-side 指针低字节 0x00 化。
4. **符号表对齐**：symtab 中函数 `st_value` 必须等于函数入口/6 字节 NOP 前缀或 `__mcount_loc` 指针；低字节 0x00 化会造成地址前移 0x10。
5. **格式字符串/ELF note**：内核日志前缀 `KERN_SOH`（0x01）在多个完整字符串中成组出现，缺失处补 0x01；ELF note 名称、bug_table 文件路径首字符按同文件其他字符串和 bug 记录偏移验证。
6. **不做盲目全局清零恢复**：只对能由上述结构/交叉引用验证的字节打补丁；不能确定用途的 0x00 保留原样并在限制章节列出。

### 2.2 补丁清单（18 字节）

| # | 模块 | 段 | VA | 原 | 新 | 原因 | 置信度 |
|---:|---|---|---|---|---|---|---|
| 1 | fmmap | rodata | `0xffffffffc0206048` | 00 | 4c | ELF note 名称 `Linux` 的首字符 `L` | 高 |
| 2 | fmmap | rodata | `0xffffffffc0206054` | 00 | ac | `__ksymtab` 的 value_offset 低字节，恢复指向 `fmmap_reg_ops@c0201000` | 高 |
| 3 | fmmap | rodata | `0xffffffffc020605c` | 00 | 22 | `__ksymtab` namespace_offset，恢复指向 `c0206b7e` 空命名空间 | 高 |
| 4 | fmmap | rodata | `0xffffffffc0206b70` | 00 | 66 | 导出符号名字符串 `fmmap_reg_ops` 首字符 `f` | 高 |
| 5 | fmmap | rodata | `0xffffffffc02061b0` | 00 | 01 | `KERN_SOH` 日志级别前缀 | 高 |
| 6 | fmmap | rodata | `0xffffffffc0206258` | 00 | 01 | `KERN_SOH` 日志级别前缀 | 高 |
| 7 | fmmap | rodata | `0xffffffffc0206338` | 00 | 01 | `KERN_SOH` 日志级别前缀 | 高 |
| 8 | fmmap | rodata | `0xffffffffc0206440` | 00 | 01 | `KERN_SOH` 日志级别前缀 | 高 |
| 9 | fmmap | rodata | `0xffffffffc02063e0` | 00 | 66 | bug_table file_disp 指向的源码路径首字符 `f`（`fmmap/fmmap/kernel/fmmap_main.c`） | 高 |
| 10 | fmmap | data | `0xffffffffc0204270` | 00 | 70 | 全局 tg 链表 `list_head.next` 自环指针，`c0204200` -> `c0204270`（prev 原已正确） | 高 |
| 11 | fmmap | data | `0xffffffffc0204948` | 00 | 10 | symtab 第 16 项 `fmmap_unmap_node` 的 `st_value` 低字节，`c0202500` -> `c0202510` | 高 |
| 12 | virtio_fmmap | text | `0xffffffffc020f081` | 00 | 53 | probe 开头缺失的 `push rbx`，与结尾 `pop rbx/pop rbp` 对应 | 高 |
| 13 | virtio_fmmap | text | `0xffffffffc020f2c9` | 00 | 41 | 缺失的 REX.B，恢复 `41 b8 c0 0c 00 00`（`mov r8d,0xcc0`，作为第 5 个参数传给 `virtqueue_add_inbuf`） | 高 |
| 14 | virtio_fmmap | text | `0xffffffffc020f3ea` | 00 | 48 | 缺失的 REX.W，恢复 `48 89 de`（`mov rsi,rbx`，向 `virtqueue_get_buf` 传缓冲区指针） | 高 |
| 15 | virtio_fmmap | data | `0xffffffffc0211148` | 00 | 08 | 模块链表 `next` 低字节，`c0204300` -> `c0204308`（fmmap module+8） | 高 |
| 16 | virtio_fmmap | data | `0xffffffffc0211639` | 00 | f0 | symtab 第 1 项 `virtio_fmmap_remove` 的 `st_value` 低字节，`c0200000` -> `c020f000` | 高 |
| 17 | virtio_fmmap | data | `0xffffffffc02116f1` | 00 | 76 | strtab 第 1 项首字符，恢复名称 `virtio_fmmap_remove` | 高 |
| 18 | virtio_fmmap | data | `0xffffffffc0211010` | 00 | 2a | virtio_find_vqs 的 `names[0]` 指针，`c0213100` -> `c021312a`，指向 rodata 字符串 `virtio-fmmap` | 高 |

### 2.3 未计入行为补丁的疑点

- virtio_fmmap 的 symtab 第 6/7 项（`virtio_fmmap_reg`、`virtio_fmmap_unreg`）原始 `st_info=0x00`，而同段其余函数为 `0x02`（FUNC）；疑似低 4 位损坏。它不影响运行行为，`build_fixed.py` 在合成 ELF 时已把所有 text 段且 `st_size>0` 的符号提升为 FUNC，故未纳入字节补丁。
- fmmap 的 module init 指针指向 `0xffffffffc020a000`，该 init 段内容不在本次 dump 中（加载后已释放/未抓取），无法确认 init 函数体，只能由 data 段中的 `miscdevice`、`ida`、`exit` 指针推断其行为。
- fmmap data+0x40 有一个未被代码引用的 `0xffffffffc0202a20` 指针（与 exit 相同），用途不明，保留原样。
- virtio data+0x18 还有一个 `0xffffffffc020f610` 指针，位于 `names` 数组相邻槽位；驱动只请求 1 个 vq，未验证其用途，保留原样。

## 3. fmmap 模块

### 3.1 身份与角色

`fmmap` 的 module struct 在 data+0x300（VA `0xffffffffc0204300`），name 为 `fmmap`。rodata 中保留 `fmmap/fmmap/kernel/fmmap_main.c` 的源码路径。模块向用户态暴露一个 misc 设备 `/dev/fmmap`，并通过 GPL-only 导出的 `fmmap_reg_ops` 允许其他模块替换注册/注销后端（`virtio_fmmap` 就是其 virtio 后端）。

核心设计可以概括为：
- 进程 A 通过 `FMMAP_IOC_REG` 让模块钉住自己的若干用户页（或一段连续虚拟区间），形成一个记录 PFN 列表的 node，并得到一个 `mmid`。
- 进程 B（或同一线程组的另一个线程/进程）通过 `FMMAP_IOC_REMAP` 提交 `{mmid, 目标vaddr}`，模块用 `vm_mmap(MAP_SHARED|MAP_FIXED_NOREPLACE)` 在 B 的地址空间建立 VMA，再把 vma 的 `vm_ops` 换成 `fmmap_vm_ops`、`vm_private_data` 指向 node，并用 `apply_to_page_range` 把 node 中的 PFN 写成 `_PAGE_SPECIAL` PTE，从而把 A 的物理页映射到 B。
- 通过 `FMMAP_IOC_UNMAP`/`FMMAP_IOC_UNREG` 以及 mmu_notifier 回调清理映射和 node。

### 3.2 段布局与关键全局对象

fmmap 代码段 0x2000 字节、数据段/rodata/ro_ai 各 0x1000 字节。主要全局对象（data 基址 `0xffffffffc0204000`）：

| data 偏移 | VA | 含义 |
|---|---|---|
| +0x000 | c0204000 | `__bug_table` 3 条记录（每项 12 字节） |
| +0x030 | c0204030 | `struct ida`（`xa_flags=0x04000005`，head 初始 0） |
| +0x040 | c0204040 | 指向 `fmmap_exit` 的孤儿指针 |
| +0x060 | c0204060 | `struct miscdevice`：minor=0x7b(123)，name=`c02064ba`=`fmmap`，fops=`c02040c0` |
| +0x0c0 | c02040c0 | `struct file_operations`：owner=module，unlocked_ioctl=`c02027d0`，open=`c0201220`，release=`c02029e0`；无 mmap 文件操作 |
| +0x1e0 | c02041e0 | `fmmap_vm_ops`（`struct vm_operations_struct`）：may_split=`c02010c0`，find_special_page=`c0201140` |
| +0x260 | c0204260 | 全局 `mmap_reg_ops` 指针，默认指向 `c02042f0` |
| +0x270 | c0204270 | 全局线程组（tg）`list_head` 表头 |
| +0x280 | c0204280 | 保护 tg/helper/node 列表的 `mutex` |
| +0x2a0 | c02042a0 | `mmu_notifier_ops`：invalidate_range_start=`c0202350` |
| +0x2f0 | c02042f0 | 默认注册表：`{vmm_default_reg=c02010f0, vmm_default_unreg=c02010d0}` |
| +0x300 | c0204300 | `struct module`（size 0x4c0） |
| +0x438 | c0204438 | module `init` 指针 = `c020a000`（init 段未 dump） |
| +0x440.. | c0204440.. | `module.mem[0..3]`：text/data/rodata/ro_ai 基址与大小 |
| +0x690 | c0204690 | `module.core_kallsyms`：symtab=`c02047c0`，num=23，strtab=`c02049e8`，typetab=`c0204b81` |
| +0x798 | c0204798 | module `exit` 指针 = `c0202a20`（`fmmap_exit`）；module 基址 +0x498 |

module 的导出符号信息：`num_kp=0`，`num_gpl_syms=1`，`gpl_syms=0xffffffffc0206054`，`gpl_crcs=0xffffffffc0206060`，`using_gplonly_symbols=1`。`__ksymtab` 项指向 `0xffffffffc0201000`（`fmmap_reg_ops`），CRC `0x9a98ef50`，名称字符串 `0xffffffffc0206b70`=`fmmap_reg_ops`。

rodata（基址 `0xffffffffc0206000`）包含：
- `0x000..`：modinfo、ELF note、版本信息；`0x098..0x138` 是 `__mcount_loc` 的 21 个绝对地址，正好对应 21 个函数入口（含 init 的 `c020a000`）；
- `0x140..0x188`：19 个 `lock` 指令重定位表；`0x492..0x49d` 两个 6 字节记录；`0x4c0..0x4d8` 7 个间接 `call rax` 重定位点；`0x4e0..` 为 ORC/unwind 与返回点表；
- 日志字符串：`c0206190`、`c02061b0`、`c02061e0`、`c0206218`、`c0206258`、`c02062c8`、`c0206300`、`c0206338`、`c0206378`、`c02063a8`、`c0206408`、`c0206440`、`c0206470`；其中多处前缀 `01 33`（KERN_SOH + 级别）被补回；
- 源码路径 `c02063e0`=`fmmap/fmmap/kernel/fmmap_main.c`；头文件路径 `c020649e`=`include/linux/thread_info.h`；模块名 `c02064ba`=`fmmap`；导出名 `c0206b70`=`fmmap_reg_ops`。

ro_ai（基址 `0xffffffffc0208000`）是 `__jump_table`：20 个 16 字节项 `{s32 code, s32 target, u64 key}`，覆盖 `0x000..0x13f`，代码跳转点对应 text 中的静态键分支，key 指向内核静态键（包括 mmap_lock tracepoint 与 hugetlb_optimize_vmemmap_key 等），其余为 0；未发现损坏。

### 3.3 关键数据结构（按目标 BTF 与反编译推断）

`struct fmmap_tg`（大小 0x80，`fmmap_open` 分配）：
| 偏移 | 含义 |
|---|---|
| +0x00 | 引用计数（open/release 维护） |
| +0x08 | 内嵌的 `mmu_notifier`，注册给 `mm` |
| +0x18 | `mmu_notifier_ops` 指针（`c02042a0`） |
| +0x40 | 所属 `mm_struct *` |
| +0x48 | 全局 tg 链表节点 |
| +0x58 | 当前线程组已映射 node 的链表头 |
| +0x68 | helper 指针（共享的 node 列表容器） |
| +0x70 | `group_leader` task_struct 指针 |
| +0x78 | `group_leader & 0xffffffffffff`（用于匹配当前进程/作为 mmid 低位） |

`struct fmmap_helper`（大小 0x18）：+0x00 零值/未知、+0x04 引用计数、+0x08 链表头（node+0x78 挂入）。

`struct fmmap_node`（`vzalloc(0x88 + nr_pages*16)`）：
| 偏移 | 含义 |
|---|---|
| +0x00 | 引用计数 |
| +0x08 | `mmid`（u64） |
| +0x10 | helper 指针 |
| +0x18 | 映射状态/busy 标志（cmpxchg 0->1） |
| +0x20 | 当前映射到的 `mm_struct *` |
| +0x28 | 当前映射到的 `vm_area_struct *` |
| +0x30 | 用户传入的映射键 vaddr（unmap 用） |
| +0x38 | 实际映射起始 vaddr |
| +0x40 | 映射长度（字节） |
| +0x48/+0x50 | 所在 tg+0x58 映射链表的 `list_head` |
| +0x58 | 源页所属 `mm_struct *` |
| +0x60/+0x68 | 源区间起始/结束 vaddr（mode 1） |
| +0x70 | 页数 nr_pages |
| +0x78/+0x80 | 所在 helper+0x08 链表的 `list_head` |
| +0x88 + 16*i | 第 i 项：`{u64 pfn, u64 vaddr}` |

偏移来源：目标内核 BTF 确认 `task_struct.mm@0x4a8`、`group_leader@0x560`、`mm_struct.mm_users@0x8c`、`mmap_lock@0xb0`、`mm_lock_seq@0xe8`；`vm_area_struct.vm_start@0`、`vm_end@8`、`vm_mm@0x10`、`vm_page_prot@0x18`、`vm_flags@0x20`、`vm_ops@0x78`、`vm_pgoff@0x80`、`vm_private_data@0x90`；`file_operations.unlocked_ioctl@0x48`、`open@0x68`、`release@0x78`、`mmap@0x58`；`mmu_notifier_ops.invalidate_range_start@0x28`；`miscdevice.minor@0`、`name@8`、`fops@0x10`。

### 3.4 函数清单与行为

函数入口有 6 字节 NOP 前缀（符号 `st_value` 指向前缀）；下表 VA 为符号表值。

| VA | 符号 | 大小 | 行为 |
|---|---|---:|---|
| `c0201000` | `fmmap_reg_ops` | 0x13 | 导出 setter：`mmap_reg_ops = arg`，返回 1 |
| `c0201020` | `find_tg_by_mmid` | 0x95 | 按当前线程组/`mmid` 查找 helper（存在跨 tg 写指针缺陷，见 3.8） |
| `c02010c0` | `fmmap_may_split` | 0xc | 恒返回 `-EINVAL`，禁止 VMA split |
| `c02010d0` | `vmm_default_unreg` | 0x19 | 取 node+0xe 的 16 位 id，调用 `ida_free(&ida, id)` |
| `c02010f0` | `vmm_default_reg` | 0x4c | `ida_alloc_range(&ida,0,0xffff,GFP_KERNEL|__GFP_ZERO)`，返回 `(id<<48) | (current->group_leader & 0xffffffffffff)`；失败返回符号扩展错误 |
| `c0201140` | `fmmap_find_special_page` | 0x50 | 由 `vma->vm_private_data` 的 node，按 `(addr-node+0x30)>>12` 取 pfn，返回 `vmemmap_base + pfn*64`；负偏移/非页对齐打印并返回 0 |
| `c0201190` | `find_or_create_self_tg` | 0x8f | 在当前进程 tg 中查找/创建 0x18 字节 helper，初始化 refcount/list 并挂到 tg+0x68；返回 helper（分配失败返回空） |
| `c0201220` | `fmmap_open` | 0x1c2 | 建立/复用 tg：分配并初始化 tg、增加 mm_users、注册 mmu_notifier、挂链、增加 group_leader 引用、设置 `file->private_data`、增加 module/tg 引用；失败返回 `-ENOMEM`/`-EFAULT` |
| `c02013f0` | `fmmap_apply_pte` | 0xc4 | `apply_to_page_range` 回调：由 node pfn 和 `vm_page_prot` 组 PTE，加 `_PAGE_SPECIAL(0x200)`，调用 `native_set_pte` 安装；返回 0 或 `-EFAULT` |
| `c02014c0` | `fmmap_register_node` | 0x75c | 核心注册：user copy、GUP 钉页、建 node、调用后端 `reg(node)` 写 mmid 到用户、加入 helper 链表 |
| `c0201c20` | `put_reg_node_pages` | 0xbf | 释放 node 中所有被 GUP 的页：ZONE_DEVICE 走 `__put_devmap_managed_page_refs`，否则减 `_refcount` 并在 0 时 `__folio_put` |
| `c0201ce0` | `fmmap_remap_node` | 0x417 | 在目标 mm 建立固定匿名共享 VMA，替换 vm_ops/private_data，`apply_to_page_range` 安装 PTE，并记入当前 tg 已映射链表 |
| `c0202100` | `fmmap_tg_cleanup_mapper` | 0x179 | 进程退出时按 `tg+0x58` 链表清理其作为重映射目标的 VMA/node（要求 node+0x20==mm，否则 BUG） |
| `c0202280` | `fmmap_tg_cleanup_reg` | 0xcd | 进程退出时按 helper 链表清理其作为源 mm 的 node（node+0x58 或 node+0x20 匹配） |
| `c0202350` | `fmmap_mmu_invalidate_range_start` | 0xd8 | mmu_notifier 回调：当事件类型为 0 且 VMA 是 fmmap VMA 时，清 private_data、解绑映射并递减 node 引用 |
| `c0202430` | `fmmap_unregister_node` | 0xd3 | 按 mmid 从 helper 链表摘除 node，清 node+0x58，减引用并按需释放 |
| `c0202510` | `fmmap_unmap_node` | 0x2bf | 按用户键 vaddr 在当前 tg 已映射链表中查找 node，清 VMA private_data、`vm_munmap`、从链表摘除并释放 |
| `c02027d0` | `fmmap_ioctl` | 0x12e | ioctl 分发：校验 file->private_data 且线程组匹配，处理 0x6d00..0x6d03 |
| `c0202900` | `fmmap_do_release` | 0xd8 | close 最后的清理：cleanup_mapper/cleanup_reg、释放 helper、摘全局链表、释放 group_leader/mm/mm/notifier/tg |
| `c02029e0` | `fmmap_release` | 0x38 | `module_put`，tg 引用减到 0 时调用 do_release |
| `c0202a20` | `fmmap_exit` / `cleanup_module` | 0x18 | `misc_deregister(&misc)`，然后 `ida_destroy(&ida)` |
| `c020a000` | (module init，未 dump) | — | 推断为注册 misc 设备并初始化 IDA |

关键调用链：
- open 链：`fmmap_open` → `mutex_lock` → 查/建 tg → `mmu_notifier_register` → `list_add` → `__module_get`；失败路径清资源并返回错误。
- register 链：`fmmap_ioctl(0x6d00)` → `fmmap_register_node` → `copy_from_user` → GUP（mmap 写锁下）→ node/helper 初始化 → `mmap_reg_ops->reg(node)`（默认 `vmm_default_reg`，virtio 时为 `virtio_fmmap_reg`）→ `__put_user_8(mmid)` → `find_or_create_self_tg` → `list_add`。
- remap 链：`fmmap_ioctl(0x6d02)` → `fmmap_remap_node` → `find_tg_by_mmid` → `vm_mmap` → `down_write(mmap_lock)` 改 VMA → `apply_to_page_range(fmmap_apply_pte)` → `list_add_tail(node+0x48, tg+0x58)`。
- unmap/unregister 链：`fmmap_unmap_node` 清 VMA + `vm_munmap` + 解链；`fmmap_unregister_node` 仅清源注册；`put_reg_node_pages` 最终释放页面；node 引用为 0 时调用后端 `unreg`。
- 进程退出链：`fmmap_release` → `fmmap_do_release` → `fmmap_tg_cleanup_mapper`/`fmmap_tg_cleanup_reg` → helper 释放 → `mmu_notifier_unregister` → `mmput` → `kvfree(tg)`。
- mmu 失效链：`fmmap_mmu_invalidate_range_start` 在目标 mm 的映射被内核拆除时同步清 VMA private_data 和 node 映射字段。

### 3.5 用户态接口（ioctl ABI）

设备：`/dev/fmmap`（misc minor 123）。只提供 `unlocked_ioctl`（没有 read/write/mmap 文件操作）。所有命令通过 `file->private_data` 对应的 tg 校验：`tg+0x70 == current->group_leader`，否则返回 `-EINVAL(-22)`。

| ioctl cmd | 方向/大小 | 用户参数结构（观测偏移） | 行为 |
|---|---|---|---|
| `0x6d00` | in/out，0x28 字节基础（mode0 可更长） | `+0x08 u64 nr_pages`；`+0x10 u64 mmid`（输出）；`+0x19 u8 mode`；`+0x20 u64 start_vaddr`（mode1）；`+0x28.. u64 addr[i]`（mode0，共 nr_pages 项） | 注册并钉住页面，输出 mmid；mode=0 逐页地址列表，mode!=0 连续区间 |
| `0x6d01` | in，8 字节 | `u64 mmid` | 按 mmid 反注册 node |
| `0x6d02` | in，0x10 字节 | `{u64 mmid @0, u64 vaddr @8}` | 把 node 重映射到当前进程的 `vaddr` |
| `0x6d03` | in，8 字节 | `u64 vaddr`（原注册/映射键） | 解除当前线程组中该 node 的映射 |
| 其他 | — | — | 返回 `-ENOTSUPP(-515)` |

ioctl 层先 `copy_from_user` 0x28/8/0x10 字节到栈，用于取得 `nr_pages`、`mode`、`mmid`/`vaddr`；注册命令随后又把**原始用户指针**传给 `fmmap_register_node` 再次拷贝完整请求（存在 TOCTOU 窗口）。

register 细节：
- `nr_pages==0` 返回 `-EINVAL`；对 `nr_pages*8+0x28`（mode0）或 `nr_pages*16+0x88`（node）做溢出/上限检查，超出触发 `WARN_ON_ONCE`/告警路径（bug_table `0xffffffffc0201b5f`，`include/linux/thread_info.h:249`，flags `0x0903`）。
- mode 0：`vzalloc(nr_pages*8+0x28)` 拷贝请求，地址数组位于 `+0x28`，逐页 `get_user_pages(addr,1,9,...)`（flags=9=FOLL_WRITE|FOLL_FORCE），每次必须返回 1；任一步失败则打印 `FMMAP ERR`（`c0206258`，line 0x229），释放已钉页面并返回错误。
- mode 1：拷贝 0x28 字节请求，取 `start=req+0x20`；用 `find_vma(current->mm,start)` 找到起始 VMA，要求 `start>=vma->vm_start`；随后用 `mas_find` 遍历与 `[start,start+nr_pages*0x1000)` 重叠的 VMA。对 `vm_flags & (VM_EXEC|VM_SHARED)==0` 的 VMA 设置 `VM_DONTCOPY(0x20000)`；若包含 EXEC 或 SHARED，则打印告警（`c02061e0`，line 0x1d0）但仍继续。最后以 `get_user_pages(start,nr_pages,9,...)` 批量钉页，返回值必须等于 `nr_pages`，否则打印 `c0206218`（line 0x216）并返回 `-EFAULT`。
- 两种模式都在 `down_write(mmap_lock)` 下完成 GUP，并在 GUP 后递增 `mm_lock_seq`、`up_write`（模拟 `vma_end_write_all` 语义）。
- 成功后为 node 分配 helper、初始化链表；node+0x70=nr_pages，node+0x58=current->mm，node+0x60/+0x68 记录源区间（mode1）；每页记录 `{pfn=(page-vmemmap_base)>>6, vaddr}` 在 node+0x88 起 16 字节项。
- 调用后端 `reg(node)`，返回值存入 node+0x08，并通过 `__put_user_8(user+0x10, mmid)` 写给用户；若 `reg` 返回负值或 put_user 失败，会打印对应错误并走回滚（调用后端 `unreg(node)`、释放页面、释放 node）。
- **返回值缺陷**：成功路径显式把 `r9=0` 后返回 0；但注册回调失败（`c0201b8b`）或 put_user 失败（`c0201bb8`）的回滚路径会恢复栈上残留的 `r9`，因此可能向用户返回非错误残留值（不一定为负），而不是错误码。

remap 细节：
- 调 `find_tg_by_mmid(req.mmid)` 得到 helper，遍历 helper+8 链表找 `node+0x08==mmid`，增加 node 引用；若 `node+0x58==current->mm`（同一 mm 重映射自己）打印 `c0206338`（line 0x13c）并返回 `-EFAULT`。
- 用 `cmpxchg(node+0x18, 0, 1)` 防止重复映射，失败返回 `-EBUSY(-16)`。
- 根据 `node+0x30` 附近的现有 VMA 进行边界修正：若目标地址已有 fmmap VMA，目标 `vaddr += 0x1000`、`nr_pages--`；若末尾已有 fmmap VMA，再 `nr_pages--`。`nr_pages==0` 时跳过 `vm_mmap`。
- `vm_mmap(NULL, vaddr, nr*0x1000, PROT_READ|PROT_WRITE, MAP_SHARED|MAP_FIXED_NOREPLACE(0x100001), 0)`；返回值与地址上限（常规 `0x7ffffffff000`，personality 相关时可能是 `0xffffe000`/`0xc0000000`）比较，越界打印 `c0206378`（line 0x158）并失败。
- 取得写锁后 `find_vma` 并对 VMA 设置 `vm_flags |= 0x4060000`（`VM_DONTCOPY|VM_DONTEXPAND|VM_DONTDUMP`），`vm_ops=&fmmap_vm_ops(c02041e0)`，`vm_private_data=node`，递增 `mm_lock_seq`，解锁。
- 记录 `node+0x20=mm`、`+0x28=vma`、`+0x30=req.vaddr`（unmap 键）、`+0x38=实际vaddr`、`+0x40=长度`；随后 `apply_to_page_range(mm, vaddr, len, fmmap_apply_pte, vma)`。失败时打印 `c02063a8`（line 0x176）并回滚状态。成功则把 node+0x48 挂到当前 tg 的 `tg+0x58` 已映射链表。

unmap 细节：
- `fmmap_unmap_node(vaddr)` 在当前 tg 的 `tg+0x58` 链表按 `node+0x30==vaddr` 查找；未找到打印 `c0206408`（`cann't find reg_node by mp vaddr %llx`）返回 `-EFAULT`。
- 对目标 mm 取写锁，`find_vma(mm,node+0x38)`；若找不到或地址早于 VMA start，递增 `mm_lock_seq`/解锁后打印 `c0206440` 返回 `-EFAULT`。
- 若 `vma->vm_private_data != node`，触发真正的 `BUG()`（ud2 位于 `c02027a8`，bug_table 第 2 条，`fmmap_main.c:416`，flags=0）。否则清 private_data、递增 `mm_lock_seq`、解锁、`vm_munmap(node+0x38,node+0x40)`（失败打印 `c0206470`），清 node+0x20..+0x40 五个 qword、解 mapped 链表、busy=0、引用减一并在 0 时清理。

### 3.6 映射机制与 `fmmap_vm_ops`

用户不能通过 `mmap()` 文件操作直接映射 `/dev/fmmap`；必须先通过 ioctl 注册并经 `0x6d02` 建立 VMA。重映射后的 VMA 具有以下特性：
- `vm_ops = fmmap_vm_ops`（`c02041e0`），其中 `may_split` 恒返回 `-EINVAL`（禁止拆分/部分调整），`find_special_page` 返回给定 vaddr 对应 PFN 的 `struct page *`。
- `apply_to_page_range` 在 VMA 上同步安装 PTE：取 `vma->vm_page_prot`，用 `node+0x88` 中的 pfn 组合 PTE 位，加 `_PAGE_SPECIAL(0x200)`，通过内核 `native_set_pte`（`0xffffffff81069950`）写入页表。
- `_PAGE_SPECIAL` 让内核在缺页处理时通过 `vm_ops->find_special_page` 找到对应 `struct page`（而不是走普通匿名页分配），因此这些 PTE 实际上是**指向被 GUP 钉住页面的特殊映射**，没有额外的物理页复制。
- VMA 标志加了 `VM_DONTCOPY`/`VM_DONTEXPAND`/`VM_DONTDUMP`，防止 fork 复制、扩展和 core dump；但 `apply_to_page_range` 的 callback 对索引没有显式 `idx < nr_pages` 边界检查，只检查 `addr >= node+0x30` 且页对齐；同样 `find_special_page` 也没有上界检查，依赖 VMA 长度与 node 大小严格一致。
- mmu_notifier 的 `invalidate_range_start` 会在目标地址空间被内核拆映射/回收时取消 VMA 与 node 的关联并释放 node 引用，避免继续持有已失效映射。

### 3.7 与内核符号及 `dev_pagemap_lazy` 的关系

通过修复后的内核导出符号表（`ksym_export.json`，由 `target_dump/kimage.full.bin`（偏移与旧 `direct.bin` 同源）的 `__ksymtab` 解出）解析出的关键内核调用：

- `ida_alloc_range` (`0xffffffff81cdb6f0`)、`ida_free` (`0xffffffff81cdb5b0`)、`ida_destroy` (`0xffffffff81cdb410`)
- `get_user_pages` (`0xffffffff812e8b20`)、`find_vma` (`0xffffffff812f84e0`)、`mas_find` (`0xffffffff81ce5100`)、`apply_to_page_range` (`0xffffffff812f24b0`)
- `vm_mmap` (`0xffffffff812cffe0`)、`vm_munmap` (`0xffffffff812fb5f0`)、`mmu_notifier_register` (`0xffffffff81337040`)、`mmu_notifier_unregister` (`0xffffffff81336b00`)
- `misc_deregister` (`0xffffffff8182cca0`)、`__module_get`/`module_put`、`mmput`、`__put_task_struct`
- 页面引用/设备页：`__put_devmap_managed_page_refs` (`0xffffffff8135fd00`)、`__folio_put` (`0xffffffff812bca50`)
- 其他：`kmalloc_trace` (`0xffffffff812dbff0`)、`vzalloc` (`0xffffffff8130ea60`)、`kvmalloc_node` (`0xffffffff812cf7d0`)、`kvfree` (`0xffffffff812cf8c0`)、`copy_from_user`、`__put_user_8`、`native_set_pte` (`0xffffffff81069950`)、`refcount_warn_saturate` 等。

`put_reg_node_pages(node)` 的释放逻辑是模块与设备页/`dev_pagemap` 的直接接口：
1. 遍历 node 的 `nr_pages` 个页；
2. 对每个 `struct page *`，取 `page->flags` 的 zone 信息 `(flags>>0x37)&7`；若 `==4`（`ZONE_DEVICE`），调用 `__put_devmap_managed_page_refs(page, 1)`，这是 `devmap` 管理页的引用释放路径；
3. 否则自减 `page->_refcount`（page+0x34），若减为 0 调 `__folio_put(page)`；
4. 该逻辑与 `get_user_pages` 钉 ZONE_DEVICE 页、`_PAGE_SPECIAL` 映射配合：如果用户把 `dev_pagemap` 管理的设备内存页（包括内核 `dev_pagemap_lazy` 懒加载/按 subsection 管理的 ZONE_DEVICE 区域）映射进 VMA，fmmap 就会通过 `__put_devmap_managed_page_refs` 维护引用。

**重要界限**：fmmap 模块的反编译/反汇编中没有直接引用 `dev_pagemap_lazy_*`、`pmem_lazy_release`、`dev_pagemap_create_lazy` 等符号。二者交互发生在内核通用层——`get_user_pages` 返回 ZONE_DEVICE 页、`__put_devmap_managed_page_refs` 回收引用，以及 `vm_ops.find_special_page`/`_PAGE_SPECIAL` 的特殊页缺页路径。`dev_pagemap_lazy` 自身的 `ready/active/failures/dying/sysfs` 状态机和 subsection 管理不在模块侧代码中。

### 3.8 安全性、鲁棒性与缺陷

1. **内核指针泄露**：`vmm_default_reg` 返回 `(ida_id<<48) | (current->group_leader & 0xffffffffffff)`，并通过 ioctl 写回用户 `user+0x10`。这不是随机 token，而是当前进程 `group_leader` task_struct 的内核地址低 48 位，KASLR 场景下可显著缩小/还原内核指针信息。`vmm_default_unreg` 也直接从 node+0xe 取高 16 位 id 调 `ida_free`。
2. **`find_tg_by_mmid` 跨线程组指针污染**：函数先在全局 tg 链表中按当前 `group_leader` 查找；若当前 tg 的 helper 为空（已 open 但未 register），则进入第二段循环按 `arg1` 查找目标 tg，并把目标 helper 写到**当前 tg 的 `tg+0x68`**，同时增加 helper 引用计数。后果：一个尚未注册的进程 B 只要知道 A 的 mmid，就能在 remap 时把自己的 tg 绑定到 A 的 helper；此后 B 的 register/cleanup/release 会共享并操作 A 的 helper/node 链表，可能破坏引用计数或在 A 的上下文留下残余节点。如果当前 tg 已有 helper，第一段循环直接返回自己的 helper，不再按传入 mmid 查找，导致普通进程无法按 mmid 重映射到其他进程（除非自身尚未建立 helper），行为与直觉相悖。
3. **`fmmap_apply_pte` 判空前解引用**：反汇编显示先读取 `vm_private_data`（`rax`），立即执行 `sub rsi,[rax+0x30]` 并检查符号/对齐，之后才 `test rax,rax` 判断是否为空。因此 VMA 若在竞态中 private_data 已被清空/尚未设置，可能在空指针检查之前触发 NULL 解引用。
4. **无边界检查的问题**：`fmmap_apply_pte` 和 `fmmap_find_special_page` 仅验证 `addr - node+0x30 >= 0` 和页对齐，未验证索引小于 `node+0x70` 页数。VMA 长度与 node 页数的约束依赖上层安装流程；如果 VMA/mremap/竞态破坏约束，可能越界读取 node 后的 PFN 数据。
5. **`fmmap_unregister_node` 空指针**：`find_tg_by_mmid(mmid)` 在 mmid 不匹配任何 tg 时返回 0，而 unregister 代码直接解引用 `*(helper+8)`，没有判空，恶意/无效 mmid 可触发内核 NULL 解引用。
6. **register 错误返回缺陷**：注册回调失败或 put_user 失败后的回滚路径恢复栈上残留 `r9` 作为返回值，用户可能收到非负/无关值而误以为成功，实际 node 已被注销并释放页面；这会造成用户态状态机不一致。
7. **mode1 的 VMA 检查只告警**：对 `VM_EXEC|VM_SHARED` 的源 VMA 只打印 `FMMAP ERR` 并继续钉页（只对可写/私有 VMA 设置 `VM_DONTCOPY`），没有拒绝执行/共享映射中的页面；GUP 还带 `FOLL_FORCE`，可强制写 COW/受保护页，权限边界较宽。
8. **同 mm 重映射检查**：remap 通过 `node+0x58 == current->mm` 阻止把 node 映射回源 mm，意图防止自映射；但依靠调用者权限和进程隔离，未看到额外的 capability/namespace 检查。能打开 `/dev/fmmap` 且知道 mmid 的进程可尝试对其他进程读取/写入被钉页面（通过合法 mmid 和重映射 VMA）。
9. **TODO/竞态面**：`fmmap_register_node` 二次 `copy_from_user`（ioctl 栈拷贝 + 函数内再拷贝）存在用户态并发改写请求结构的 TOCTOU 窗口；mmu_notifier、cleanup、unmap 之间依赖 mutex 和 `node+0x18` busy 标志，出错路径和 BUG_ON 较多。
10. **清理遗漏**：`fmmap_mmu_invalidate_range_start` 只清 VMA 关联和 node+0x20 起的映射字段并 `list_del(node+0x48)`，不清理 `node+0x58`（源 mm）和 helper 链表中的 `node+0x78`，因此 node 仍残留在 helper 列表中（直到 release cleanup_reg 才按 mm 匹配处理）。需关注重复失效/释放时的引用计数和链表一致性。
11. **模块初始化/退出**：`fmmap_exit` 先 `misc_deregister` 再 `ida_destroy`，没有显式清理仍存活的 tg/node 全局链表（若模块强制卸载，依赖引用计数阻止卸载，但异常路径仍需注意）。GPL 导出 `fmmap_reg_ops` 可被任意内核模块调用改写全局函数表，属于高权限接口。

## 4. virtio_fmmap 模块

### 4.1 身份与角色

`virtio_fmmap` 是一个 virtio 驱动，module struct 位于 data+0x140（VA `0xffffffffc0211140`），名称 `virtio_fmmap`。它通过 `virtio_driver`（data+0x20 起，`driver.name=0xffffffffc0213137`=`virtio_fmmap`，owner 为 `&__this_module`）匹配 device id `0x32`（id_table 位于 rodata `0xffffffffc0213150`，`device=0x32`、`vendor=0xffffffff`）。

角色：作为 fmmap 的可替换后端，注册 `virtio_fmmap_reg` / `virtio_fmmap_unreg` 到 fmmap 的全局 `mmap_reg_ops`。当 fmmap 核心注册/注销 node 时，virtio_fmmap 把请求（26 字节头）+ 页 PFN 数组通过 virtqueue 发送给 virtio 主机侧，并读取响应。

### 4.2 段布局与关键对象

text VA `0xffffffffc020f000` size 0x1000；data `0xffffffffc0211000` size 0x1000；rodata `0xffffffffc0213000` size 0x1000。

data 主要偏移（基址 `0xffffffffc0211000`）：
| data 偏移 | VA | 含义 |
|---|---|---|
| +0x000 | c0211000 | `__bug_table` 1 条：bug_addr_disp=-0x1e9f → `c020f161`(ud2)，file_disp 指向 `c021310c`=`include/linux/virtio_config.h`，line 0x112=274，flags=0x0901（`WARN_ON_ONCE` 类） |
| +0x010 | c0211010 | `virtio_find_vqs` 的 `names` 数组（首项修补后指向 `c021312a`=`virtio-fmmap`） |
| +0x018 | c0211018 | 第二个 names/指针槽，值 `c020f610`（当前只请求 1 个 vq，用途未确认） |
| +0x020 | c0211020 | `struct virtio_driver`：driver@0（name、bus `0xffffffff82c4a860`、owner）、id_table@+0x90=`c0213150`、probe@+0xc0=`c020f070`、remove@+0xd0=`c020f000` |
| +0x110 | c0211110 | fmmap 后端 ops 表：`{virtio_fmmap_reg=c020f540, virtio_fmmap_unreg=c020f5b0}` |
| +0x120 | c0211120 | `wait_queue_head`（等待队列，供 config_changed 唤醒） |
| +0x140 | c0211140 | `struct module`（size 0x4c0） |
| +0x148/+0x150 | c0211148/c0211150 | module 链表 next/prev（与 fmmap/hpvs_proxy 的 module 链表相连） |
| +0x158 | c0211158 | module 名称 `virtio_fmmap`（内联字符串） |
| +0x600 | c0211600 | 全局请求缓冲区指针（probe 中 `kmalloc_trace(..., __GFP_ZERO, 0x1a)` 分配） |
| +0x608 | c0211608 | 原始自旋锁（保护请求缓冲区/发送状态） |
| +0x60c | c021160c | 完成标志（`fmmap_notify` 置 1） |
| +0x610 | c0211610 | 全局 virtqueue 指针 |
| +0x618 | c0211618 | `core_kallsyms.symtab` |
| +0x6f0 | c02116f0 | `core_kallsyms.strtab` |
| +0x786 | c0211786 | `core_kallsyms.typetab` |
| +0x5d8 | c02115d8 | module exit 指针 = `c020f610`（`virtio_fmmap_driver_exit`，module+0x498） |

rodata（基址 `0xffffffffc0213000`）：`0x0d0` 附近 `01 34`+`virthp_probe: failed to find vq!`（`c02130d2`），`0x0f4` 附近 `01 36`+`virtio_fmmap: ready!`，`0x10c`=`include/linux/virtio_config.h`，`0x12a`=`virtio-fmmap`，`0x137`=`virtio_fmmap`，`0x150`=id_table。rodata 未发现损坏补丁。

### 4.3 函数清单与行为

| VA | 符号 | 大小 | 行为 |
|---|---|---:|---|
| `c020f000` | `virtio_fmmap_remove` | 0x3a | 调 `config_ops->reset(vdev)`、`config_ops->del_vqs(vdev)`，然后 `kfree(*(c0211600))`；未恢复 fmmap 全局 ops |
| `c020f040` | `fmmap_notify` | 0x28 | 设置 `*(u32*)c021160c=1`，`__wake_up(&c0211120)`；作为队列回调 |
| `c020f070` | `virtio_fmmap_probe` | 0xfa | 分配 0x1a 请求缓冲、`virtio_find_vqs` 创建 1 个 vq、调用 `fmmap_reg_ops(&c0211110)`、打印 ready、执行 `virtio_device_ready` |
| `c020f170` | `fmmap_vq_send_action` | 0x3cd | 构造/提交 virtqueue 请求（26B 头 + PFN 数组页），等待完成、回收缓冲区并释放临时内存 |
| `c020f540` | `virtio_fmmap_reg` | 0x70 | 加锁、构造 action=1 的注册请求（nr_pages、mmid 等位置）、发送、读取响应；返回响应值 |
| `c020f5b0` | `virtio_fmmap_unreg` | 0x60 | 加锁、构造 action=2 的注销请求（写 mmid 到 req+2）、发送并读取响应 |
| `c020f610` | `virtio_fmmap_driver_exit` / `cleanup_module` | 0xc | `unregister_virtio_driver(&my_virtio_driver)` |

probe 流程（修复后）：
1. `kmalloc_trace(kmalloc_caches[...], GFP_KERNEL|__GFP_ZERO, 0x1a)` 申请 26 字节请求缓冲，存入 `c0211600`。
2. 在栈上准备 `vq` 和回调数组，`virtio_find_vqs(vdev, 1, &vq, &callbacks, names=&c0211010, desc=0)`；回调为 `fmmap_notify`，名字为 `virtio-fmmap`。
3. `find_vqs` 失败：打印 `virthp_probe: failed to find vq!` 并返回错误（反编译路径中未见释放刚分配的请求缓冲，疑有泄漏）。
4. 成功：`*(c0211610)=vq`，调用 `fmmap_reg_ops(&c0211110)`（`fmmap` 导出的 setter），把全局 `mmap_reg_ops` 替换为 virtio 后端；打印 `virtio_fmmap: ready!`。
5. 执行 `virtio_device_ready`（内联）：读取 `status=config_ops->get_status(vdev)`；若 `status & VIRTIO_CONFIG_S_DRIVER_OK(0x4)` 已置位，在 `c020f161` 触发 `WARN_ON_ONCE`（bug_table 指向 `include/linux/virtio_config.h:274`，flags 0x0901）；随后 `status |= 4`，调用 `config_ops->set_status(vdev, status)`。
6. 返回 0。

remove 流程：调用 `config_ops->reset(vdev)`（ops+0x28）、`config_ops->del_vqs(vdev)`（ops+0x38），然后 `kfree` 请求缓冲区。它没有调用 `fmmap_reg_ops` 恢复默认表，也没有清除全局 vq/等待队列状态；若 virtio_fmmap 被卸载而 fmmap 仍在，`mmap_reg_ops` 仍指向模块 data 段的 `c0211110`，后续 fmmap 调用 reg/unreg 会产生悬空函数指针（UAF/控制流劫持风险）。

`fmmap_notify` 是 virtqueue 的 config_changed/回调，运行在中断/通知上下文：置完成标志并唤醒等待队列 `c0211120`。

### 4.4 请求/响应协议与 `fmmap_vq_send_action`

请求缓冲区 26 字节（`0x1a`）由 `c0211600` 全局指针保存：
- 偏移 `+0x00`：u8 action（`1`=REG，`2`=UNREG）；
- 偏移 `+0x02`：UNREG 时写 u64 mmid（node+0x08）；
- 偏移 `+0x12`（18）：REG 时写 u64 nr_pages（node+0x70）；
- 其余字节清零（`virtio_fmmap_reg` 清 req+1、req+9、req+0x11 三个 qword 及 req+0x19 字节；`virtio_fmmap_unreg` 同样清）。

PFN 数组：node+0x88 起每 16 字节一项，取每项前 8 字节（pfn）；`fmmap_vq_send_action` 以 `nr_pages = *(u64*)(req+0x12)` 计算 `npages = ceil(nr/512)`（每页 4KB 可存 512 个 u64 PFN）。
- 分配 `npages*8` 的指针数组（`vmalloc` 类调用 `0xffffffff8130ebf0`）和 `npages` 个 4K 页（`__get_free_pages(gfp=0xdc0, order=0)`），把 PFN 逐项拷贝到这些数据页中；
- 用 `virtqueue_get_vring_size(vq)` 取 vring 大小，分配 `vring_size * 32` 字节的 scatterlist 数组（`__kmalloc(..., 0xcc0)`）；
- 对 26 字节请求调用 `sg_init_one(sg, req, 0x1a)`，对每个 PFN 数据页调用 `sg_init_one(sg, page, 0x1000)`；通过 `virtqueue_add_inbuf(vq, sg, 1, buf, 0xcc0)` 逐批加入输入缓冲（每批最多 `vring_size-1` 个页面描述符），然后 `virtqueue_kick(vq)`；
- 通过 `prepare_to_wait_event`/`schedule`/`finish_wait` 在 `wait_queue c0211120` 上等待完成标志 `c021160c`（由 `fmmap_notify` 设置）；随后用 `virtqueue_get_buf(vq, &len)` 回收所有已提交缓冲，保留第一个返回的缓冲区指针；
- 释放 PFN 数据页（`free_pages` `0xffffffff813132f0`）、指针数组（`kvfree`）和 scatterlist（`kfree`）；返回第一个回收的缓冲区指针（通常是请求缓冲，主机把响应写回其中）。

响应字段（由 `virtio_fmmap_reg/unreg` 从返回缓冲区读）：
- REG：优先读 `*(u64*)(resp+0x0a)`，若为 0 则读 `*(u64*)(resp+0x02)`，作为注册结果/mmid 返回；
- UNREG：读 `*(u32*)(resp+0x0a)` 作为返回码。

`virtio_fmmap_reg(node)`：`_raw_spin_lock(&c0211608)`；取全局 req，清零特定字段，设 action=1，写 `nr_pages=node+0x70`；`fmmap_vq_send_action(req, node+0x88)`；读响应；`_raw_spin_unlock`；返回响应值。
`virtio_fmmap_unreg(node)`：同样加锁、清零、action=2，写 `mmid=*(u64*)(node+0x08)` 到 req+0x02；`fmmap_vq_send_action(req, 0)`；读响应的 u32 并返回；解锁。

### 4.5 安全性/鲁棒性

1. **睡眠-原子上下文/自旋锁问题**：`virtio_fmmap_reg`/`virtio_fmmap_unreg` 持有原始自旋锁 `c0211608`，而其调用的 `fmmap_vq_send_action` 使用 `prepare_to_wait_event` + `schedule` 等待队列，包含睡眠。这会在原子上下文睡眠，可能触发内核 `scheduling while atomic` 警告/死锁（尤其若中断回调也需该锁或完成事件延迟）。
2. **卸载后悬空 ops**：probe 调用 `fmmap_reg_ops(&c0211110)` 替换全局表；remove/exit 没有恢复默认表。若两者卸载顺序不当（virtio_fmmap 先卸载、fmmap 后使用），fmmap 回调将跳到已释放模块数据段，构成 UAF/潜在任意控制流。
3. **probe 失败路径资源泄漏**：find_vqs 失败打印错误后直接返回，未见 `kfree(req)`；请求缓冲可能泄漏。
4. **锁只保护部分状态**：全局 req 缓冲由自旋锁保护，但 `fmmap_vq_send_action` 的等待/回收过程跨锁睡眠；`fmmap_remove` 未获取该锁就 reset/del_vqs/kfree，存在竞态。
5. **主机侧信任边界**：模块把被钉页的 PFN 直接交给 virtio 主机（可能位于 host/管理程序），响应决定 mmid/返回值；主机侧设备是本驱动的信任根，若主机不可信，可影响内核状态/内存访问。

### 4.6 与 fmmap 的联动总结

1. `fmmap` 初始化后默认注册后端为 `vmm_default_reg/unreg`；`virtio_fmmap` probe 成功后覆盖为 `virtio_fmmap_reg/unreg`。
2. 用户 `FMMAP_IOC_REG` → `fmmap_register_node` 调用当前后端 `reg(node)` → virtio 发 REG 请求（含 nr_pages 与 PFN 数组）→ 返回 mmid 存 node+0x08。
3. `FMMAP_IOC_UNREG` / 最终 node 释放 → 后端 `unreg(node)` → virtio 发 UNREG 请求（含 mmid）→ 返回状态。
4. fmmap 的 `node` 生命周期、VMA 重映射、`_PAGE_SPECIAL` 页表安装仍由 fmmap 完成；virtio_fmmap 只提供注册/注销远端元数据的传输层。

## 5. 与 `dev_pagemap_lazy` 的交互（模块侧视角）

- 无直接函数调用：反编译和重定位中未见模块调用 `dev_pagemap_lazy_*`/`dev_pagemap_create_lazy`/`dev_pagemap_release_lazy` 等内核新符号；`__ksymtab` 依赖解析也未出现这些导出名。
- 间接接口一：`get_user_pages`（FOLL_WRITE|FOLL_FORCE）可钉住属于 `ZONE_DEVICE` 的页（设备 DAX/持久内存/dev_pagemap 设备内存）。这些页由内核 `dev_pagemap` 管理；若由 `dev_pagemap_lazy` 创建的 lazy 设备页被钉住，释放时 fmmap 的 `put_reg_node_pages` 通过 zone_type==ZONE_DEVICE 分支调用 `__put_devmap_managed_page_refs(page,1)`，依赖该 API 正确回收 devmap 引用。
- 间接接口二：fmmap 安装的是 `_PAGE_SPECIAL` PTE，并通过 `find_special_page` 把 PFN 还原成 `struct page`；这对处理 `ZONE_DEVICE` 特殊页是必要的，内核缺页路径据此识别设备页而非普通匿名页。
- 间接接口三：`virtio_fmmap` 把 PFN 数组发给 virtio 主机侧，主机可直接以物理地址访问这些页；模块不区分普通页/ZONE_DEVICE 页，也没有向 `dev_pagemap_lazy` 查询状态（`ready/active/failures/dying` 等）。因此若设备页处于 lazy 迁移/回收阶段，模块侧没有显式同步，依赖内核 GUP/页引用机制与 mmu_notifier。
- 结论：fmmap/virtio_fmmap 不直接管理 `dev_pagemap_lazy` 状态机；它们是设备页的“用户页钉住 + 跨进程重映射 + PFN 外发”通道，和 `dev_pagemap_lazy` 的交集是 ZONE_DEVICE 页的引用生命周期与特殊映射路径。

## 6. 反编译质量与未恢复部分

- `fmmap_fixed_decomp.c`：21 个函数全部反编译成功；大部分函数控制流、结构体偏移与调用关系清晰。`fmmap_register_node`/`fmmap_remap_node` 等大函数中存在 Ghidra 对栈变量、`rbp` 帧的启发式命名误差，但结合反汇编可核对关键分支。`fmmap_exit` 尾部是跳转 `ida_destroy`，反编译器在 `ud2`/尾部数据处截断，需结合原始反汇编理解。
- `virtio_fmmap_fixed_decomp.c`：7 个函数均有输出；`fmmap_vq_send_action` 的反编译在 `ret` 后错误串入了后续 `virtio_fmmap_reg` 的代码片段，且部分栈变量/参数识别不准（如 `mov [rbp+8]` 被显示为参数），因此 `send_action` 与 `reg/unreg` 的细节以 `virtio_fmmap_fixed_disasm.txt` 和人工核对为准。
- 内核函数名：大部分通过目标内核 `__ksymtab` 导出表确认；有若干个未导出的内部函数只能根据调用模式命名/标注，包括 `0xffffffff811545a0`（printk 类）、`0xffffffff8130ebf0`（vmalloc 类）、`0xffffffff81d0c1e0`（schedule 类）、`0xffffffff81139850`（finish_wait 类）、`0xffffffff81069950`（native_set_pte 类）；它们的精确符号名置信度中等，但不影响模块逻辑判断。
- `fmmap` 的 module init（`c020a000`）位于未 dump 的 init 段，无法给出真实 init 代码；仅能从 `miscdevice`、`ida`、`fmmap_exit` 和字符串推断其执行 `misc_register`/`ida_init`。
- 目标内核导出表不含所有内部符号，且内核镜像本身仍有其他损坏点（由其他 agent 修复）；本报告只依赖可靠的导出表和模块内证据。

## 7. 可复现命令

在仓库根目录执行（依赖 rizin 0.9.1 与 rz-ghidra 0.9.0 插件）：

```bash
cd /home/zzx/projects/kata-kernel-dump
# 1) 按 artifacts/patches.tsv 从原始段生成 artifacts/fixed/（脚本校验 old 字节，不修改原始 dump）
python3 target_dump/analysis/fmmap/scripts/apply_patches.py
# 2) 用 artifacts/fixed/ 段和模块 core_kallsyms 重建合成 ELF
python3 target_dump/analysis/fmmap/scripts/build_fixed.py
# 3) rz-ghidra 反编译（生成 *_fixed_decomp.c 与完整 pdg 文本）
python3 target_dump/analysis/fmmap/scripts/decompile_fixed.py
# 单独反汇编检查
rizin -q -e scr.color=0 -c 'aaa; s 0xffffffffc020f170; pdf' \
  target_dump/analysis/fmmap/artifacts/virtio_fmmap_fixed_synth.elf
```

说明：`apply_patches.py` 读取 `target_dump/modules/extracted/` 的原始段并应用 `artifacts/patches.tsv`（逐条校验 old 字节）写出 `artifacts/fixed/`；`build_fixed.py` 读取 `artifacts/fixed/` 与模块自身 `core_kallsyms` 重建两个合成 ELF；`decompile_fixed.py` 对固定后的 ELF 调用 rz-ghidra 生成 `.c` 和完整 `pdg` 文本。

## 8. 交付文件清单

- `REPORT.md`（本文件）
- `artifacts/patches.tsv` / `artifacts/patches.json`：18 条补丁（VA、old/new、原因、置信度）
- `artifacts/fixed/fmmap.{text,data,rodata,ro_ai}.bin`、`artifacts/fixed/virtio_fmmap.{text,data,rodata}.bin`
- `artifacts/fmmap_fixed_synth.elf`、`artifacts/virtio_fmmap_fixed_synth.elf`（含修正后的 module 符号表；text 函数符号已设 FUNC）
- `decompiled/fmmap_fixed_decomp.c`、`decompiled/virtio_fmmap_fixed_decomp.c`、`decompiled/decomp/`（逐函数 `.c`）
- `decompiled/fmmap_fixed_disasm.txt`、`decompiled/virtio_fmmap_fixed_disasm.txt`
- `artifacts/ksym_export.json`（目标内核 `__ksymtab` 解析结果，用于解析外部内核符号）
- `scripts/apply_patches.py`、`scripts/build_fixed.py`、`scripts/decompile_fixed.py`（复现/分析脚本）
