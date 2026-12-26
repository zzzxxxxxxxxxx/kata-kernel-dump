# 主线 Linux 6.6.95 与目标内核函数级对比

分析对象：`6.6.95.bck.4-rc6-amd64`（GCC 12.2.0，ByteDance STE-Kernel），对比基线为主线上游 Linux 6.6.95。

## 结论摘要

- 使用目标内核内嵌 IKCONFIG 提取的配置（3,680 行，1,444 个 `=y`、0 个 `=m`）和同一版本工具链（GCC 12.2.0-14、GNU ld 2.40）完成了主线 6.6.95 构建。
- 主线 `vmlinux.o` 中 57,606 个函数/代码符号与目标 `symbols.runtime.map` 的 57,826 个符号（57,727 个唯一地址）配对得到 **57,464 对**。
- 配对函数中 41,207 个（**71.7%**）在字节或语义级完全一致；9,763 个（17.0%）的差异仅来自已识别的运行时补丁站点；1,910 个（3.3%）为 `__SCT__` 静态调用桩；100 个（0.17%）经启发式判断仅差寄存器名/栈槽偏移；剩余 **4,483 个（7.8%）** 为仍待进一步归因的残余差异（2,407 个 `diff_code` + 2,076 个 `diff_operand`）。
- 目标内核相对主线上游 6.6.95 存在大量厂商功能、回移和配置差异：目标独有函数 265 个，主线独有函数 64 个；残余差异中还混杂了编译/内联差异、PIE 模拟差异与运行时补丁后的代码形态。
- 因此不能把残余 4,483 个函数直接等同于 4,483 个源码差异函数；本报告给出的是函数级可复现筛子，残余列表用于后续人工审查和精确源码比对。

## 构建与配置

- 目标配置提取自 `target_dump/kimage.full.bin` 内嵌 IKCONFIG（`IKCFG_ST` 位于 `0x1006faa`，gzip 配置位于 `0x1006fb2..0x1006c680`）。
- 工具链位于 `/tmp/deb12`：GCC `12.2.0-14`、binutils `2.40`、bc `1.07.1`、pahole `1.24`；源码为 kernel.org `linux-6.6.95`，解压在 `/tmp/kbuild/linux-6.6.95`。
- 先完成非 PIE 主线 `vmlinux` 构建；随后在 `/tmp/kbuild/linux-6.6.95/arch/x86/Makefile` 中模拟目标 `CONFIG_X86_PIE=y`：将 `KBUILD_CFLAGS += -mcmodel=kernel` 替换为 `-fPIE -include $(srctree)/include/linux/hidden.h -Wa,-mrelax-relocations=no`，追加 `-mstack-protector-guard-reg=gs -mstack-protector-guard-symbol=__stack_chk_guard`，并在 `LDFLAGS_vmlinux` 中加入 `--no-relax`。
- PIE 模拟最终链接仍因缺少 GOT/linkscript 支持而失败（`ld: Unexpected GOT entries detected!`、`undefined reference to __stack_chk_guard`），因此函数对比使用已包含全部编译对象的 `/tmp/kbuild/linux-6.6.95/vmlinux.o`（约 968 MB，ET_REL）。
- `olddefconfig` 无法在 vanilla 6.6.95 中保留的 17 项目标配置（均已在报告和对比中视为缺失/差异来源）：`ACPI_MADT_WAKEUP`、`BYTEDANCE_DEV_PAGEMAP_LAZY`、`CC_HAS_CUSTOMIZED_STACKPROTECTOR`、`EROFS_FS_BACKED_BY_FILE`、`EXTENDED_RANDOMIZE_BASE`、`FORCE_DYNAMIC_FTRACE`、`MEMCG_BGD_RECLAIM`（目标为 n）、`MEMCG_SWAP`、`NETKIT`（目标为 n）、`PVM_GUEST`、`RELOCATABLE_UNCOMPRESSED_KERNEL`、`RELOCATION_TABLE_SIZE=0x00200000`、`TSM_MEASUREMENTS`、`TSM_REPORTS`、`VIRTIO_MMIO_HP`、`VIRTIO_MMIO_MSI`、`X86_PIE`。

## 对比方法

脚本：`target_dump/analysis/mainline-compare/scripts/compare_pie.py`。

- 解析目标 `symbols.runtime.map`、`vmlinux.o` 的 ELF64 符号/段/`SHT_RELA` 重定位；目标静态地址与运行时地址相差固定 slide，目标符号 span 到下一个符号。
- 归一化：剥离目标函数入口 6 字节 NOP / 主线 `__fentry__` call 前缀；清理尾部 nop/int3 对齐填充；将 RIP 相对位移、`gs:`/`fs:`、重定位地址、直接分支目标符号名做语义归一化；目标本地分支与主线重定位按符号名集合求交匹配。
- 识别并屏蔽运行时补丁站点：解析 `vmlinux.o` 的 `.altinstructions`、`.retpoline_sites`、`.static_call_sites`、`__jump_table`、`.parainstructions`，按站点原指令长度在目标和主线两侧相同相对字节区间替换为补丁占位符。目标配置 `CONFIG_RETHUNK` 未开启，故没有 `.return_sites`/`.call_sites`。
- 识别 `__SCT__*` 静态调用桩；对残余 `diff_code`/`diff_operand` 再做一次寄存器名与栈相对偏移归一化的启发式归类（`codegen_only_diff`）。

## 结果统计

目标符号 57,826（唯一地址 57,727），主线 `vmlinux.o` 符号 57,606，成功配对 **57,464**；标签符号 93，目标独有 265，主线独有 64，目标重复配 4，主线重复配 78。

配对函数的最终分类（`category_codegen`）：

| 分类 | 数量 | 占配对比例 | 说明 |
|---|---:|---:|---|
| `same_bytes` | 9,288 | 16.2% | 归一化后字节序列一致 |
| `same_sem` | 31,919 | 55.6% | 语义 token 序列一致（地址/位移等归一化） |
| `runtime_static_call` | 1,910 | 3.3% | `__SCT__*` 静态调用桩，运行时被改写 |
| `patch_only_diff` | 9,763 | 17.0% | 原始差异仅位于已识别运行时补丁站点（原始 `diff_code` 8,665 + `diff_operand` 1,098） |
| `codegen_only_diff` | 100 | 0.2% | 启发式：原始 `diff_operand`，仅寄存器名/栈槽偏移不同 |
| `diff_operand` | 2,076 | 3.6% | 残余：操作数/立即数/结构偏移差异 |
| `diff_code` | 2,407 | 4.2% | 残余：指令序列/指令数差异 |
| `empty` | 1 | 0.0% | 空函数 |
| **合计** | **57,464** | **100%** | |

运行时补丁站点统计：`vmlinux.o` 中共 33,612 个，映射到 12,541 个函数：

| 站点类型 | 数量 |
|---|---:|
| `.altinstructions` (`alt`) | 7,767 |
| `.retpoline_sites` (`retpoline`) | 9,814 |
| `.static_call_sites` (`static_call`) | 3,074 |
| `__jump_table` (`jump_label`) | 5,223 |
| `.parainstructions` (`paravirt`) | 7,734 |

残余差异的补丁站点分布：`diff_code` 中 1,757 个函数含补丁站点、650 个不含；`diff_operand` 中 189 个含补丁站点、1,887 个不含；`codegen_only_diff` 中 4 个含补丁站点、96 个不含。

## 未配对符号

### 目标独有（265）

主要为目标内核厂商/配置/回移代码，例如：

- PVM/TDX/SNP/CC 平台：`pvm_relocate_kernel`、`pvm_cpuid`、`pvm_read_msr`、`pvm_read_cr3`、`pvm_write_cr3`、`pvm_flush_tlb_*`、`tdx_kexec_begin`、`tdx_map_gpa`、`tdx_hcall_get_quote`、`tdx_mcall_extend_rtmr`、`snp_kexec_*`、`cc_platform_clear/set`、`enc_kexec_begin_noop/finish_noop`。
- 配置/回移类：`dev_pagemap_lazy_*`、`sparse_*`、`branch_counter_width_show`、`branch_counter_nr_show`、`glc_limit_period`、`glc_get_event_constraints`、`intel_pmu_lbr_counters_reorder.isra.0`、`intel_pmu_lbr_save_brstack`、`xen_set_vsyscall_page`、`acpi_mp_*`、`io_apic_modify_irq`、`irq_msi_compose_msg`、`arch_msi_root_irq_domain`、`erofs_fileio_*`、`fuse_resend`、`__relocate_kernel`、`__SCT__tp_func_tsm_mr_*`。
- 其中不少名称在 vanilla 6.6.95 源码中不存在（如 `cc_platform_clear`、`branch_counter_width_show`、`glc_limit_period`、`xen_set_vsyscall_page`、`irq_msi_compose_msg`、`arch_msi_root_irq_domain`）；也有名称存在但未进入主线 `vmlinux.o` 的函数（如 `io_apic_modify_irq`）。这些不能用“纯配置差异”解释。

### 主线独有（64）

包括目标中已移除/替换或内联的 vanilla 函数，例如 `__tdx_hypercall_ret`、`ftrace_modify_code_direct`、`disable_sept_ve`、`pv_native_wbinvd`、`pci_dev_restore`、`unix_collect_queue`、`__ip6_append_data`、`erofs_allocpage`、`erofs_release_pages`、erofs `map_blocks` tracepoint 系列、`dup_mmap`、`rmqueue_bulk`、`section_deactivate`。

另外，`mainline_only` 中有 15 个 `__raw_spin_unlock_irq.constprop.0`（`constprop` 符号合计 17 个），反映目标与主线的内联/`constprop` 决策差异；`target_only` 中也有 10 个 `constprop`、4 个 `.isra` 符号。这部分属于编译器优化/内联差异，不等同于源码函数缺失。

## 残余差异解释与样例

### 1. 编译/内联差异

- `actions_show`：目标用 `r15` 保存 desc、无栈溢出；主线 PIE 模拟用 `rax` 并 `sub rsp,8; mov [rsp],rax`；两边逻辑语义一致，仅寄存器分配/栈帧不同。
- `__cgroup_kill`、`__dax_invalidate_entry`：目标把 `__raw_spin_unlock_irq` 内联并出现运行时 paravirt 后的 `call __raw_callee_save___pv_queued_spin_unlock; ... sti`，主线则是调用独立的 outline 符号；因此主线该函数没有对应补丁站点可屏蔽。
- `__blk_throtl_bio`：栈槽偏移（`[rsp+4]` vs `[rsp+12]` 等）与寄存器选择不同。
- `__flush_tlb_all`、`__cpa_flush_all`：目标有 alt/paravirt 站点，且函数尾部/中间存在被内联或布局不同导致的 ret/指令数量差异。
- `__raw_callee_save___pv_queued_spin_unlock`：目标符号 span 在 `ret` 处结束，主线对象同一符号尾部还含 slowpath 14 字节；与符号布局/内联相关。

### 2. 配置/结构体/立即数差异

- `__alloc_pages`：目标 `cmp qword ptr [rax - 1376], 0`，主线 `[rax - 1384]`，相差 8 字节结构体字段偏移；同时含 jump_label/static_call 站点，属于结构布局或厂商回移差异。
- `__dev_change_flags`：目标 `mov edx, 8645`，主线 `mov edx, 8641`（相差特性 bit 0x4），这是代码内立即数/特性掩码差异，不是补丁噪声。
- `__tdx_hypercall`：目标 12 条指令，主线 21 条，目标实现明显是厂商/回移版本。
- `__pci_reset_bus`、`__bpf_prog_map_compatible`、`__cgroup_account_cputime_field`：指令数、分支结构或寄存器分配明显不同，需结合目标源码/补丁进一步确认。

### 3. 仍未完全归因

- 残余 `diff_code` 2,407 个、`diff_operand` 2,076 个中仍有部分是对同一源码因 PIE 模拟工具链、内联、`constprop`、结构体布局或运行时补丁形态不同造成的。
- 目标内核使用了带厂商 PIE/自定义栈保护支持的构建（`CONFIG_X86_PIE`、`CC_HAS_CUSTOMIZED_STACKPROTECTOR`），而本对比只能使用标准 Debian GCC 12.2.0-14 加近似 PIE flags 重编；`actions_show` 等样例说明目标编译器/编译选项的效果并不完全等同模拟结果。
- 目标镜像捕获的是已运行过 alternatives/paravirt/static_call/jump_label/retpoline 补丁的内核；当目标与主线在内联/函数划分上不同，补丁站点位置无法简单按字节偏移对齐。

## 产物

本报告归档于 `target_dump/analysis/mainline-compare/`：

- `REPORT.md`：本报告；
- `scripts/compare_pie.py`：对比脚本；
- `artifacts/summary.json`：统计摘要；
- `artifacts/target_only.txt`、`artifacts/mainline_only.txt`：未配对符号；
- `artifacts/diff_code.txt`、`artifacts/diff_operand.txt`、`artifacts/codegen_only_diff.txt`、`artifacts/patch_only_diff.txt`：残余/补丁类函数列表；
- 完整逐函数 TSV 和扫描输出在 `/tmp/kbuild/compare_pie_out8/`（约 5.5 MB），未纳入仓库以控制体积。

## 复现

1. 准备同版本工具链、`/tmp/kbuild/linux-6.6.95` 源码树和 `/tmp/target.config`；
2. 按报告“构建与配置”一节应用 PIE 模拟修改并执行 `make vmlinux`，保留 `vmlinux.o`（最终链接失败不影响对象对比）；
3. 运行：

```bash
python3 target_dump/analysis/mainline-compare/scripts/compare_pie.py \
  --vmlinux /tmp/kbuild/linux-6.6.95/vmlinux.o \
  --kimage target_dump/kimage.full.bin \
  --map target_dump/symbols/symbols.runtime.map \
  --out-dir /tmp/kbuild/compare_pie_out
```

脚本依赖仓库内 `target_dump/analysis/hpvs/scripts/x86util.py`（通过 `libcapstone.so.5` 反汇编）。