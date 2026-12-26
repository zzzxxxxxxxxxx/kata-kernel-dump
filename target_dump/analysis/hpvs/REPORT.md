# HPvS 模块行为分析与损坏字节修复报告（hpvs_030507 / hpvs_proxy）

目标：内核 6.6.95.bck.4-rc6-amd64（GCC 12.2.0）中的两个 ByteDance 内部 bytevs/HPVS 厂商模块 `hpvs_030507` 与 `hpvs_proxy`（源码路径 `/data.system.ste.virtualization.bytevs_1.0.0.373`；公开渠道未检索到对应开源项目）；日志前缀 `hpvs-3.5.7` / `hpvs-proxy-3.5.7`，符号版本 30507 = 3.5.7）。本报告基于 CPU 执行语义无依赖的静态字节分析、模块自身 `core_kallsyms` 符号恢复、损坏字节原位修补、合成带符号 ELF 与 rizin 0.9.1 + rz-ghidra 0.9.0-1.1 反编译。**全程未调用 `mcp__rea__*`，未使用 `objdump`，未修改原始 dump。**

输出目录：`target_dump/analysis/hpvs/`。

---

## 1. 结论摘要

- **功能定位**：两者共同构成 ByteDance 内部 bytevs/HPVS（虚拟化存储/安全文件系统组件）的 FUSE 实现及版本热升级框架；公开渠道未检索到对应开源项目，底层复用/移植了 Linux 的 FUSE、vduse、vringh、virtio_ring 代码，但 HPVS 层与热升级 proxy 层未见公开来源。`hpvs_030507` 是具体实现模块：注册 FUSE/virtiofs 文件系统、字符控制设备、vduse（vhost-vduse）设备、PFS/GSV 资源管理、升级/降级 stage 回调，并向内核注册 tracepoint。`hpvs_proxy` 是稳定转发/切换层：暴露 sysfs 升级控制接口，保存当前/新版本 `vsm`（versioned security/virtiofs module）对象，把 VFS inode/dentry/file/address_space/vm_ops、virtio 配置与 DMA 操作转发给当前 `vsm`，并在 `update`/`freeze`/`unload` 流程中切换或卸载模块。
- **模块间关系**：两者是 module 链表中的相邻节点（`hpvs_030507.list.next = &hpvs_proxy.list`，`hpvs_proxy.list.prev = &hpvs_030507.list`）。`hpvs_030507` 的 `init_*_ops` 系列函数从 `hpvs_proxy` 的 data 段（`0xffffffffc0226xxx`）复制 `vs_*` 包装函数地址到自身的 VFS/驱动函数表，说明 `hpvs_030507` 依赖 `hpvs_proxy` 导出的 `vs_proxy_fs`、`vs_*` 符号（跨模块符号解析）。升级由 `hpvs_proxy` 状态机驱动，调用 `hpvs_030507` 的操作表回调（如 `pfs_upgrade_module`、`pfs_upgrade_stage`、`fuse_upgrade`、`vduse_upgrade` 等）。
- **修复结果**：`hpvs_proxy.text` 原位修补 **208 字节**（65 处函数入口 NOP/首字节 + 143 处函数体内被零化的前缀/指令字节），全部为 `0x00 -> 非零`，修补后与原文件字节 diff 精确等于清单 208 条；`hpvs_proxy.data`、`hpvs_proxy.rodata` 未修改。`hpvs_030507.text` 经函数线性/递归反汇编、RIP-relative 目标、调用/跳转目标与函数间 gap 全量审计，**未发现需要修补的指令字节（0 条代码补丁）**；但其 `core_kallsyms` 符号表严重损坏，修复了 **242 个 st_value** 并重构符号名/入口对应（详见 §4、§6）。
- **能力/安全含义**：模块运行于内核态，拥有 `CAP_SYS_ADMIN` 校验的 sysfs 控制接口、自定义 `/dev` 字符设备 ioctl（创建/销毁 vduse 设备、用户态内存 pin、IOTLB 映射/导出 fd）、FUSE 请求/响应转发、字符设备 debug 统计和升级状态机。升级参数来源于 sysfs 且允许指定超时/触发卸载；正确性高度依赖内核模块引用计数、锁和跨版本兼容校验。详见 §5。

---

## 2. 模块加载映像与结构校验

清单与已提取段（`target_dump/modules/mods_table.txt`）：

| 模块 | 段 | VA | 声明大小 | 备注 |
|---|---|---|---|---|
| hpvs_030507 | text | 0xffffffffc023e000 | 0x38000 | 无代码补丁 |
| hpvs_030507 | data | 0xffffffffc0277000 | 0x1c000 | 采集清单记缺失 2 字节，但提取文件长度仍为 0x1c000；缺失偏移未在清单中给出，未改 data |
| hpvs_030507 | rodata | 0xffffffffc0294000 | 0x1c000 | 字符串/格式/日志 |
| hpvs_030507 | ro_ai | 0xffffffffc020a000 | 0x1000 | 起始内容形态异常（0ad70400 59d70400 ...），非可执行代码，未用于反编译 |
| hpvs_proxy | text | 0xffffffffc0219000 | 0xc000 | 已修复 208 字节 |
| hpvs_proxy | data | 0xffffffffc0226000 | 0x5000 | module struct 偏移 0xdc0（VA 0xffffffffc0226dc0） |
| hpvs_proxy | rodata | 0xffffffffc022c000 | 0xa000 | 日志/格式/全局名 |

### 2.1 module struct 实测（按干净 BTF 布局：size 0x4c0，core_kallsyms@0x390，mem@0x140，exit@0x498，refcnt@0x4a0）

- `hpvs_030507`：**module struct 在 data 文件偏移 0xb0c0（VA 0xffffffffc02820c0）**。lead 初始消息写的 data offset 0x20c0 实测为字符串/数据区，不是 module struct；此处按 0xb0c0 解析与 name/list/exit/core_kallsyms 全部自洽。字段：`name='hpvs_030507'`，`state=0`，`init=0xffffffffc020c000`，`exit=0xffffffffc0275790`（`pfs_module_exit`/`cleanup_module`），`refcnt=2`，`core_kallsyms={symtab=0xffffffffc028a758, num_symtab=683, strtab=0xffffffffc028e760, typetab=0xffffffffc0291f46}`。`mem[0]`: base=0xffffffffc023e000,size=0x38000；`mem[1]`: base=0xffffffffc0277000,size 字段读为 `0x10001c000`（异常，实际段大小 0x1c000，应为损坏/陈旧字段）；`mem[2]`: base=0xffffffffc0294000,size=0x1c000；`mem[3]`: base 读为 0xffffffffc0200000,size=0x1000,mtn=0xffffffffc0282000，与清单 ro_ai VA 0xffffffffc020a000 不一致（按清单为准；module struct 是 dump 读失败/陈旧区域）。`arch=0x1800`，`taints=0x3000`；`list.next=0xffffffffc0226dc8`（hpvs_proxy.list），`list.prev=0xffffffffc02d5d08`。
- `hpvs_proxy`：data 偏移 0xdc0（VA 0xffffffffc0226dc0）。`name='hpvs_proxy'`，`state=0`，`init=0xffffffffc020a000`，`exit=0xffffffffc0223fe0`（与 `proxy_exit`/`cleanup_module` 同址），`refcnt=6`，`core_kallsyms={symtab=0xffffffffc0227280, num_symtab=285, strtab=0xffffffffc0228d38, typetab=0xffffffffc022a03c}`。`mem[0]`: 0xffffffffc0219000/0xc000；`mem[1]`: 0xffffffffc0226000/0x5000；`mem[2]`: 0xffffffffc022c000/0xa000；`mem[3]`: 0/0（无 ro_ai）。`arch=0xcc5`，`taints=0x3000`；`list.next=0xffffffffc0211148`，`list.prev=0xffffffffc02820c8`（hpvs_030507.list）。
- 两模块 `init` 指针 `0xffffffffc020c000` / `0xffffffffc020a000` 均不落在本模块 text，而位于相邻已卸载/复用模块的 ro_ai 附近；`init` 段（`struct module_memory` t=4..6）在加载完成后会被释放，module struct 中保留的是陈旧指针。故**无法从已提取段反编译模块级 init wrapper**；初始化逻辑通过 `core_kallsyms` 中未释放的 `pfs_init_module`、`fuse_init`、`dstruct_init`、`vduse_init` 等分析（置信度中高）。`cleanup_module` 同理，通过 `pfs_module_exit` 等实现函数分析。
- 两个模块均在 `target_dump/modules/mods_table.txt` 与 module 链表中，无 `.modinfo` 独立段；版本从字符串与操作表确认 3.5.7。

---

## 3. hpvs_proxy 行为分析（稳定代理/热升级层）

### 3.1 角色与总体架构

`hpvs_proxy` 不直接实现文件系统数据路径，而是：
1) 维护全局 `curr_vsm` / `new_vsm` 两个版本化操作对象，所有 VFS/virtio/DMA 调用经 `vs_*` 包装函数先 `vsm_begin_access()` 获取当前 `vsm` 并增加访问计数，再间接调用其操作表，结束后 `vsm_end_access()`。
2) 暴露 sysfs 控制属性（`freeze`、`freeze_timeout_s`、`status`、`unload`、`upgrade`、`upgrade_timeout_s`），实现原子升级状态机、冻结/解冻、卸载与故障回退。
3) 作为稳定符号层，让 `hpvs_030507` 的 VFS/driver 表可以引用固定的 `vs_*` 地址，实现模块热替换而不改变上层注册的 kernel 函数指针。

`hpvs_proxy` 源码路径线索（rodata）：`/data.system.ste.virtualization.bytevs_1.0.0.373/build/proxy/main.c`。全局名含 `vs_proxy_fs`, `virtio_proxy_module`, `upgrade_is_broken`, `register_vs_module`, `vs_pfs_driver`, `vs_virtcfg_ops`, `vs_dma_ops`, `vs_k_type`, `vs_device_attr`, `vs_fs_type`, `vs_fsc_ops`, `vs_super_ops`, `vs_inode_ops`, `vs_x_handler`, `vs_dentry_ops`, `vs_file_ops`, `vs_nu_file_ops`, `vs_aops`, `vs_export_ops`, `vs_vm_ops`, `vs_sf_ops`。

### 3.2 关键全局变量（VA 均来自 hpvs_proxy.data，0xffffffffc0226xxx）

| 全局 | 偏移 | 用途（据反编译/引用） |
|---|---|---|
| curr_vsm | 0xc0226aa0 | 当前活跃 vsm 指针（对象：+0 module*, +8 name, +0x10 version, +0x18 ops 表；可能 +0x14 亦存版本/标志） |
| new_vsm | 0xc0226aa8 | 待升级/替换的新 vsm 指针 |
| vsp 锁 | 0xc0226ab0 | 互斥锁（`lock_vsp`/`unlock_vsp` 使用） |
| no_unload | 0xc0226ad4 | 禁止卸载标志（`vsp_set_no_unload`） |
| stop_send | 0xc0226ad8 | 升级阶段停发计数/标志 |
| stop_recv | 0xc0226adc | 升级阶段停收标志 |
| send/recv/none 计数 | 0xc0226ae0/6ae8/6af0 | per-CPU 请求统计（`get_vsp_status` 遍历 cpumask 0xffffffff82b732a0 汇总） |
| fail_count | 0xc0226af8 | 升级失败请求计数 |
| upgrading / timeout / err | 0xc0226bb8 / 0xc0226bc0 / 0xc0226bc8 附近 | `upgrade_is_broken` 依据：broken、fail_count、超时与错误码 |
| 全局等待队列 | 0xc0226b70 等 | `freeze`/`resume` 唤醒 |
| 升级超时/冻结超时配置 | 0xc0226020 + 0x20 等 | sysfs 属性 store 写入 |
实际字段语义以反编译为准，部分偏移仅由指令确认（置信度中）；所有修改仅涉及 text，未改这些全局初值。

### 3.3 sysfs 接口与升级/冻结/卸载逻辑

- 属性名（rodata）：`freeze`, `freeze_timeout_s`, `status`, `unload`, `upgrade`, `upgrade_timeout_s`。日志前缀 `hpvs-proxy-3.5.7`。
- `set_upgrade_timeout_s`（0xffffffffc0219000, size 0x5c）：`kstrtoint(in,0,&val)`；解析成功且 `val==0` 返回 `-EINVAL`；否则把值写入 `**(arg2+0x20)`（全局升级超时变量），返回 0。
- `set_freeze_timeout_s`（0xffffffffc0219060, size 0x64）：解析整数，要求 `val-1 < 0xe10`（即 1..3600 秒），否则 `-EINVAL`；成功写全局冻结超时。
- `upgrade_is_broken`：若 `broken != 0`：`err != 0` 直接返回 err；`fail_count > 0` 置 err=`0xffffff00`(-256) 返回 `-16`；否则与全局超时比较，超时置 err=`0xffffffc2`(-62) 返回 `-62`；其余返回 0。
- `register_vs_module(arg)`（0xffffffffc0219300）：加 `vsp` 锁；检查 `module_is_live(arg->module)`，失败日志 `module may unloading` 并返回 `-16`；若 `new_vsm` 已存在，日志 `may one new user is try to get proxy module` 并 `module_put(new_vsm->module)` 后覆盖；写 `arg+0x14 = 0x772b`（30507）；若 `curr_vsm` 为空则设为 `arg` 并调用 `ops[0]` 初始化，失败则回滚清 `curr_vsm`、`module_put` 并返回错误；否则作为 `new_vsm`。日志/错误返回路径清晰。
- `trigger_upgrade`（0xffffffffc02190d0，thunk 到 `upgrade_module` 0xffffffffc021a4e0）：状态机主流程（stage 编号与字符串 `prepare/start/flush send/send end/flush recv/recv end/resume recv/resume send` 对应）：
  1. `lock_vsp`；检查 `curr_vsm`/`new_vsm`，两者都需要（有升级目标）；
  2. `vsp_call_upgrade_stage(0)` 准备；清 `upgrade_err`、记录升级开始时间、置 `upgrading=1`；
  3. `stage 1` → `stop_send_inc()`；`stage 2` → `__vsp_wait_end(1)`（等待已发送请求结束）；`stage 3` → `stop_recv_inc()`；`stage 4` → `__vsp_wait_end(2)`（等待已接收请求结束）；
  4. `stage 5` → `vsp_call_upgrade_module()`，再调用 `vsp_call_degrade_module()`（当新版本低于当前版本时），随后 `vsp_replace_curr_module()` 切换当前操作表，`vsp_resume_recv()`；
  5. `stage 6` → `vsp_resume_send()`，`stage 7` → 等待 none/fail 队列结束，`stage 8`；
  6. 任意阶段失败进入回滚/超时等待路径，最终清 `upgrading=0`、唤醒 `upgraded_wq`、清 `upgrade_err`、解锁。
  说明：stage 回调经 `new_vsm->ops` 的 `+0x20` 调用（`vsp_call_upgrade_stage` 日志打印阶段名与 ret）；`upgrade_module/degrade_module` 经 ops 表 `+0x10`/`+0x18`。
- `trigger_unload`（0xffffffffc0219150, size 0x1a6，修补 5 处）：检查模块 live；检查全局计数/引用；通过 `module_refcount` 读引用计数，若计数与预期不符日志 `module refcount is %d` 并调用清理/拒绝路径；成功时清 `curr_vsm`/`new_vsm`，对旧对象 `module_put`，清理全局注册对象，递减计数并 `module_put(self)`；错误返回 `-16`。
- `trigger_freeze(arg)`（0xffffffffc0219c50, size 0x187，修补 2 处）：解析 0/1：0=解冻，调用当前 vsm 的 freeze/resume 回调并递减/唤醒停发；1=冻结，递增 `stop_send`，等待相关计数/工作项结束（带超时），再调用当前 vsm 的冻结回调（ops+0x38/0x40），失败返回 `-95`；非法值 `-EINVAL`。
  - 名称/关系：`trigger_freeze` 中会引用当前 `curr_vsm` 操作表；本模块直接与 `hpvs_030507` 的 `pfs_upgrade_stage` 交互。
- `get_vsp_status`（0xffffffffc0219820, size 0x116）：通过 `sysfs_emit` 类函数格式化大段状态：`stop_send/stop_recv`、per-cpu 汇总的 `send_count/recv_count/none_count/fail_count`、`curr/new vsm` 的 name/version/+0x28、`upgrade_is_broken` 的 broken/err/timeout。
- `proxy_exit`（0xffffffffc0223fe0, size 0xbd）：遍历清理全局对象列表、释放 per-CPU 计数（`free_percpu`）等。

### 3.4 `vs_*` 转发包装层（约 280 个函数）

反编译显示统一模板：保存寄存器与栈 canary（`gs:[rip+...]`），从对象（fuse_conn、super_block inode、file 等）字段取控制块，`mov dword [rsp+4],0`，读取 per-CPU/当前上下文，调用 `vsm_begin_access()`（0xffffffffc021a7c0，带 CPU/上下文参数），取出 `curr_vsm->ops` 对应表项间接调用，最后 `vsm_end_access()` 并检查 canary。覆盖：
- `vs_fs_type_kill_sb/init_fs_context`；`vs_fsc_*`（parse/reconfigure/dup）；
- `vs_super_ops`: alloc_inode/put_super/sync_fs/freeze_fs/show_options/remount_fs/show_devname/show_stats/shutdown；
- `vs_inode_ops`: create/lookup/link/unlink/symlink/mkdir/rmdir/rename/getattr/setattr/permission/get_acl/set_acl/listxattr/tmpfile/fileattr_get/...；dentry_ops: hash/compare/revalidate/weak_revalidate/manage/d_iput；
- `vs_file_ops`: open/release/read/write/read_iter/write_iter/llseek/iterate_shared/ioctl/compat_ioctl/poll/mmap/flush/fsync/fasync/lock/flock/setlease/splice/ read_folio 等；
- `vs_aops`: read_folio/readahead/writepage/writepages/write_begin/write_end/direct_IO/invalidate_folio/launder_folio/release_folio/swap_activate/swap_rw/error_remove_page；`vs_vm_ops`: fault/map_pages/page_mkwrite/set_policy；`vs_export_ops`: encode_fh/fh_to_dentry/fh_to_parent/get_parent；
- `vs_x_*` xattr 转发；`vs_virtdrv_*`（probe/remove/validate/scan/config_changed/freeze）；`vs_v_*`（virtio_config_ops：get/set/get_features/finalize_features/find_vqs/bus_name/get_status/reset/generation/...）；`vs_dma_*`（map/unmap/alloc/free/mmap/sync/sgtable/map_page/map_sg...）；`vs_kt_*`（kthread 创建/停止/命名空间/ownership 等包装）。

### 3.5 数据对象与协议

- vsm 对象：见 §3.2；name/version/ops 函数表是热升级切换的核心数据结构；`register_vs_module` 要求 new/old 通过 `module` 引用计数保护（`module_is_live`/`module_put`）。
- 日志/格式字符串含 `stop_send/stop_recv/send_count/recv_count/none_count/fail_count`、`curr/new vsm`、`version/gv_num`、`is_upgrading/upgrade_err`、`upgrade stage[%d] %s ret=%d`、`in atomic context`、`kmalloc failed`、`xa store failed, err=%d`、`can not find pid=%d`。
- `upgrade timeouts`/`freeze timeouts` 经 sysfs 可调；fail_count 用于判定升级损坏。

---

## 4. hpvs_030507 行为分析（FUSE/virtiofs/vduse/PFS 实现）

### 4.1 初始化/退出与资源框架

`hpvs_030507` 通过 `dstruct`（资源描述表）、`gvs`（global virtual/security 资源组）、PFS（proxy filesystem service? 按函数/全局命名）、FUSE、virtio_fs、vduse 分成若干子系统；每个子系统有 `*_init` / `*_upgrade` / `*_degrade` / `*_stage2` / `*_cleanup` 生命周期函数，并由操作表 0xc027eba0（7 项 0x30 字节）驱动。

- `pfs_init_module`（0xc02401a0, size 0x15b）：遍历 0xc027eba0 起 7 项 0x30 描述项，依次调用 init 回调（参数 `0xc0281180`）；任一项失败则逆序调用已成功项的 cleanup 回调并打印失败日志返回错误；全部成功后再次遍历调用每项 `+0x28` 回调（post-init/stage2）。这是 030507 的核心二级初始化编排。
- `pfs_revert_unload`（0xc02400b0, 10B）；`pfs_upgrade_module`（0xc02405a0, 0x1b2）：将配置从 arg 复制到全局 `0xc0281180`（+0x20/+0x28，上限 0xc02811a8），遍历 7 项调用 `+0x18` 升级回调（arg1, 全局配置）；失败回滚/清零；成功后遍历调用 `+0x28` 回调。
- `pfs_upgrade_stage`（0xc0240300, 0x299）：按 stage 分派：
  - stage 1：遍历 `0xc028a6b0+0x28` 链表，对每个 virtqueue 调 `fsvq_flush_done_work(...,0)`；
  - stage 2：`flush_pgvs_wqs` + `virtio_fs_drain_vqs_upgrade`；
  - stage 0：按 arg 版本执行降级/兼容检查（`hpvs_fs_degrade_check_030128` 0xc025a8a0、`vduse_degrade_check_030132` 0xc0273620、`hpfs_degrade_check_030151` 0xc0263870、`hpvs_fs_degrade_check_readdir_path` 0xc025a8f0）；版本分支包括 0x75ac/0x75b0/0x75c8/0x75d0/0x75d5/0x7725/0x7727/0x7728；不满足返回 `-95`；
  - stage 5：遍历 `0xc028a748` 表，`kmalloc` 并调用 `0xffffffff81729e20` 插入；
  - stage 8：调用 `virtio_fs_upgrade_end` + `vduse_upgrade_end`；
  - 其他 stage 返回 `-22`。
- `pfs_degrade`（0xc0263900, 0x6f）：遍历 `0xc028a6b0`，版本 <= 0x75ac 或条件位时清 virtqueue 标志（`piVar2[5] &= 0xf9`）并遍历 fsvq 数组清 `+0xe8` flags（`&=0xcf`）；`pfs_upgrade`（0xc02638f0, 9B）空返回；`pfs_stage2`（0xc0263970, 0xda）遍历链表调用 `do_pfs_stage2.constprop.0`；`pfs_init`（0xc0263740, 0x10e）设置/注册 pfs 全局对象并错误计数；`pfs_module_exit`/`cleanup_module`（0xc0275790）释放全局 `0xc02811a0` 并返回。
- `pfs_gvs_init/upgrade/degrade/stage2/cleanup`：管理全局 PFS 状态对象 0xc028a6b0：`pfs_gvs_upgrade`（0xc02634d0, 0x20c）创建对象（`0xc0240800(2)`）；版本 > 0x75b0 直接返回；否则分配 `nr_cpu_ids` 个 `alloc_workqueue("hpvs_fs-wq-%d", flags 0x52, max_active=nr_cpu_ids*2)` 数组和 bound 工作队列 `hpvs_fs-wq-bound`；失败回滚走 `0xc02629e0` 并返回 `-ENOMEM`。`pfs_gvs_stage2`（0xc0263700, 0x34）设置工作对象字段（+0x90/+0x98/+0xa0=3）。`pfs_gvs_degrade`（0xc02636e0, 0x20）版本 <0x75b1 调用回滚并清 0xc028a6b0。`pfs_gvs_cleanup`（0xc0263400, 0xcc）销毁工作队列并释放对象。
- `dstruct_init`/`__dstruct_init`/`__dstruct_cleanup`/`dstruct_stage2`：从 0xc027e240 起 50 项 ×0x30 的资源描述表按版本初始化和回滚资源，用 `vs_add_gsv`/`vs_clean_gv` 维护全局；`__dstruct_init` 分配 kzalloc 并调用 init 函数，失败回滚返回 `-ENOMEM`/`-22`。

### 4.2 FUSE / virtiofs 实现

- `fuse_init`（0xc0259690, 0x97）：`sanitize_global_limit(&0xc028265c,&0xc0282658)`，注册文件系统（`0xffffffff8138ff70(*(0xc0282588))`），失败记录日志/计数。
- `fuse_gvs_init`（0xc0258c00, 0x855）：创建全局 fgvs（0xc028a670）；分配 xattr 前缀数组并复制字符串 `""`、`system.posix_acl_access`、`system.posix_acl_default`、`hpvs_fsctl`、`hpvs_fuse`；初始化 kobject `hpvs_fs` 和挂载点 `connections`；创建 slab `pfuse_inode`（size 0x3a0，ctor 0xc021d1a0）与 `fuse_request`（size 0x100）；初始化 req layouts、自身链表、锁/等待队列；写全局指针数组（0xc028a6a0 等）；调用 `vs_add_gv(1,fgvs)`。`fuse_gvs_cleanup`（0xc0259460, 0x118）逆序清理。
- `fuse_conn_init`（0xc0251680, 0x469）：清零并初始化 `struct fuse_conn`：保存若干字段、重设 per-CPU 统计区域、初始化 mutex/spinlock/waitqueue（`__init_rwsem` 等）、自初始化双向链表（+0x70/+0x78、+0x80/+0x88、+0x128/+0x130、+0x3e0/+0x3e8、+0x458/+0x460、+0x3f8/+0x400）、默认 `max_background=12` 与 `congestion_threshold=9`（+0x118=0x90000000c）、`+0x160=1`、`+0x418=1`；调用 `__init_waitqueue_head`（+0x408）与获取 vsm 版本；设置 `arg+0x40=0x100000020`、`+0x470=1` 等；若关联上层对象则原子递增 +0x104。
- `fuse_backend_init`（0xc024f980, 0x1a5）：初始化 fuse_backend 的 rwsem、链表、字段、两个 0x1000 大小的后台 token 结构（内含 ~64 个 0x18 链表节点与 waitqueue），保存到 arg；分配 0x2000 内存，失败 `-ENOMEM`。
- `fuse_init_file_inode`（0xc024f290, 0x7b）：将 inode->i_mapping 的 aops 设置为 `*(0xc0282640)` / `*(0xc0282638)`（v2/v1 表），初始化 inode 链表/锁/字段；`fuse_init_common`（0xc02470c0）设置 `super_operations` 为 `*(0xc0282608)`。
- `fuse_upgrade`（0xc0259750, 0xc73）：按版本迁移全局连接（fgvs+0x68 链表）的布局/统计字段：
  - 空链表且 version>0x75c4 时只初始化 fgvs+0xe8；
  - 若某连接启用某 feature 且目标版本 <0x75b1，判定不兼容返回 `-95`（日志）并失败；
  - version<0x75c5 时为有 feature 的连接分配两块 per-CPU 数组（`__alloc_percpu(0x80,8)`×2，后台 token 数组）并初始化；
  - version<0x75c8/0x75c9 清理/设置特定字段；
  - version<=0x75cf 检查 0x80 项后台 token 链表均为空（否则 `-EBUSY`）并清零 per-CPU 计数、分配新 per-CPU 数组；
  - 汇总遗留 per-CPU 计数到当前 CPU 并清零；失败返回 `-ENOMEM/-EBUSY/-95`。
- `fuse_degrade`（0xc025a3d0, 0x306）：按版本 0x75d0/0x75c8/0x75c5/0x75a0 清理 virtiofs/vduse/fuse 对象、释放数组/缓冲区、汇总并清零 per-CPU 计数、释放 conn 相关内存。
- 文件接口：`fuse_file_read_iter`（0xc024d610, 0x1a2）与 `fuse_file_write_iter`（0xc024cfa0, 0x66c）实现 FUSE 直接/缓存读写：检查 file flags（O_DIRECT 返回 EIO 或走 direct_io）、inode/conn 状态、背景写标志与 feature 位，普通路径走 `generic_file_read_iter`/`generic_perform_write` 并更新 size/统计，direct 路径构造 kiocb 调 `fuse_direct_io`/`fuse_direct_IO`；错误含 `-EIO/-ENOMEM`。
- `fuse_do_ioctl`（0xc024e360, 0xd05）：解析 FUSE_IOCTL 请求（`FUSE_IOCTL` 0x40086602 / 0x80086601 / 0x80087601 等），按 ioctl 编码提取 in/out size，构造最多 0x10 项 iovec 与页数组（`alloc_pages`/`kzalloc`），拷贝用户输入，构造 `fuse_args`（opcode 0x27 FUSE_IOCTL）调用 `fuse_simple_request`，处理返回值/兼容 32 位 iovec，拷贝响应回用户并释放页/数组；`fuse_file_ioctl`（0xc024f070，size 0x85）与 `fuse_file_compat_ioctl`、`fuse_dir_ioctl`/`fuse_dir_compat_ioctl` 为入口，统一进入 `fuse_do_ioctl`。
- `fuse_dir_ioctl`（0xc02433f0, 0x36）、`fuse_dir_compat_ioctl`（0xc02433b0）：调用 `fuse_ioctl_common`（0x10/0x11 参数区分）进入同一路径。
- `fuse_vsm_version_read`（0xc0241450）实际返回常量 `obsolete, replaced with bdg_status\n`；`fuse_enable_dma_premap_read`（0xc0240e40）同样返回该常量。符号表中 0xc0241680 亦名为 `fuse_vsm_version_read`（185B）：经锁/`fuse_conn_get` 后读 conn+0x118 并以 `%u\n` 格式化输出。注意 conn+0x118/+0x11c 在 `fuse_conn_init` 中初始化成 12/9（常见 max_background/congestion_threshold 默认值），符号名与字段语义存在歧义，需保留原始地址判断（详见 §7）。
- `fuse_conn_congestion_threshold_read/write`（0xc0241740/0xc02419c0）：读 conn+0x11c；写要求 `*ppos==0`，解析整数，校验 `capable(CAP_SYS_ADMIN)` 与上限 `min(global 0xc0282658, 0xffff)`，写入 conn+0x11c。
- `icache_count_read`（0xc0241800）、`icache_scan_write`（0xc02418e0）：经 conn 锁/引用保护读取/写入 conn+0x428（inode cache 计数/扫描参数）；`req_stats_write`（0xc0241d60, 0x71）：`memdup_user_nul` 用户输入（长度<0x1000），调用 `latency_exec_queries` 统计请求延迟，成功后推进 `*ppos` 并释放；超长返回 `-E2BIG`。

### 4.3 调试/统计接口（VFS/字符/控制文件）

- `ops_flags_ioctl`（0xc0241080, 0xb5）：magic ioctl `0x40088200`（读）与 `0x40088201`（写）操作 8 字节用户结构（u32 flag + u16?）；经 `vs_get_gvs_pflag`（0xc0240820）读取/设置 gvs 的 pflag，flag 需 <3，错误返回 `-EINVAL`/`-EFAULT`。这是 030507 暴露给上层（可能 hpvs 用户态守护进程）的行为开关接口。
- `stats_show`（0xc0241160, 0x2e1）：kmalloc 0x11a8 缓冲，锁 fuse mutex 并 `fuse_conn_get`，遍历所有 CPU 汇总 per-CPU 统计（每 CPU 0x960 字节，40 字节分块（5×u64）数组及额外 3 组），输出 `readdir:`/`read:`/`write:` 统计与每个 request queue/cpu 的 `%d: %lu %u`，最后 `fuse_conn_put`/kfree；无 conn 返回 `-ENODEV`。
- `dbg_status_show`（0xc0242200, 0x978）：输出 `fuse_conn` 完整调试快照：minor/dev/vsm version/uid/gid/max_read/max_write/max_background/congestion_threshold/num_background/active_background/background req 队列长度/initialized/blocked/connected/aborted/conn_error、各 feature 位（async_read/atomic_o_trunc/export_support/writeback_cache/parallel_dirops/.../lookup_path/header_ext/readdir_path）、squash_type、num_waiting(per-CPU +0x4b0 求和)、input queue 状态（pending/interrupt/forget/forget_batch 队列长度）、super_block 字段（s_dev/s_flags/s_iflags/s_magic/s_count/s_active），最后 `fc_call_show_status`。
- `vq_attr_show/store`（0xc026bf30/0xc026bea0）：如果 attr 对象提供回调（arg2+0x10 show / +0x18 store）则转发到对应 vq 设备 sysfs 属性，否则日志并返回 `-EIO`。
- `irq_use_wq_show`、`irq_affinity_show`、`enable_dead_handler_show/store`、`dead_timeout_show/store`、`abort_conn_store`、`k_store`：vduse 设备 sysfs 属性；`enable_dead_handler_store` 根据 0/0x1a/2 选择 timeout handler 并写 `dev+0x4a8`，`dead_timeout_store` 经 `kstrtouint` 写 `dev+0x4a0`，`abort_conn_store` 置 `dev+0x411=1` 并 wake_up。

### 4.4 virtio_fs / vduse 设备与 I/O 控制

- `virtio_fs_probe`（0xc025b790, 0xa39）：virtio 驱动 probe：分配/初始化 virtio_fs 对象、virtqueue/通知请求、vhost iotlb、工作队列、文件系统注册等（深度反编译，部分损坏/合并处见 §7）。
- `virtio_fs_upgrade_start`（0xc0263b50, 0xa3）：遍历 `*(0xc028a6b0)+0x28` 的 virtqueue 链表，对每个 vq 的请求队列 [0x2c,0x2e) 调 `fsvq_flush_done_work(vq,0)`，并调用 hpvs_proxy 的 `0xc02190e0`（冻结/升级断开检查），非 0 立即返回错误；成功返回 0。`virtio_fs_upgrade_end`（0xc0263c00, 0x8d）对相同队列调用 0xc02648f0 完成清理。
- `vduse_init`（0xc02728d0, 0xc8e）：检查设备上限 0xc027e0f0/0xc027e0f8，分配全局 vduse 对象存 0xc028a748（0xdc0 大小），初始化 mutex/链表/原子计数，创建字符设备区/设备类/属性组/工作队列（"vduse_ctrl"/"vduse_dev"）、slab 缓存 `vduse_ctrl`/`vduse_dev`、global iovad，注册 sysfs，`vs_add_gv(3, global)`，错误逐级回滚返回 `-ENOMEM/-22`。
- `vduse_ioctl`（0xc026cab0, 0x17e3, body+6；本模块最大 ioctl 处理函数）：全局锁保护，file->private_data 为控制上下文（API version/connected 等）。主要命令：
  - `0x8100` 返回 API 版本；`0x8101` 设置 API 版本（<0x100）；
  - `0x41008102` CREATE_DEV：`copy_from_user` 0x140 字节配置，校验 `vq_num<=0x1000`、`queue_size<=0x1000`、vendor/device type、dev_id/name 唯一性，分配 vduse_dev（0xdc0）、virtqueue 数组（每 vq 对象），初始化锁/链表/设备节点、timeout handler（cfg timeout_type 0x1a/2 -> fs/blk handler），加入全局链表，失败回滚；
  - `0x41008103` DESTROY_DEV：按 name 查找设备，若已连接返回 `-EBUSY`，否则加锁摘链、删除 cdev/device、释放 vq 与 dev；
  - `0x41028123` 解锁转 `vduse_virtio_ioctl.constprop.0`；
  - `0xc0288124`（ADD_IOTLB?）`copy_from_user` 0x28 字节映射结构，要求已 connected，校验 iova 对齐后调用 `ngh_iov_push_iotlb`（0xc0268320 附近）写入 global iovad 并标记 connected；
  - `0xc0408125` 按 iova 范围在 itree 查 iotlb，引用计数+，计算权限/文件标志，申请 fd 并 `fd_install`，返回 fd（失败回滚引用）；
  - `0xc0288126` 遍历 global iovad itree，将映射项（0x40 字节结构）复制到用户数组（最多 count 项）并回写数量；
  - 其它命令返回 `-EINVAL`。
- `vduse_dev_ioctl`（0xc0271100, 0xf14）：设备 fd ioctl：
  - `0x80088111` 调 `vduse_virtio_ioctl`；`0x40088105` 绑定 vq index 与 eventfd（`copy_from_user` 8B，校验 index < dev->vq_num）；`0x40048106` 注入 vq IRQ（按 use_wq 走 workqueue/eventfd）；`0x80088107` 清理/重置；
  - `0x40308118` 注册用户内存（UMEM）：`copy_from_user` 0x30 结构化范围（检查 padding 为 0、页对齐），pin_user_pages，建立 `vduse_domain_add_user_bounce_pages` 映射并保存；`0x40308119` 注销 UMEM；
  - `0xc001811b` 读设备状态单字节；`0xc0308115` 查询 vq 信息（0x30 结构）；`0xc030811a` 查询 iova 范围映射；`0xc0208104` 获取 iotlb fd；
  - 其他命令返回 `-EOPNOTSUPP`（-0x203）。
- `vduse_dev_write_iter`（0xc026e5d0, 0x255）：`copy_from_user` 0x210 字节消息头，校验尺寸；加锁遍历 dev+0x3b8 链表按消息 id 匹配，复制到固定节点并 `wake_up` 通知，失败返回 `-EINVAL` 并日志；用于内核/用户态 vduse 消息同步。
- `vduse_upgrade`（0xc0273640, 0x258）：创建/绑定 vduse global 对象 0xc028a748；目标版本 <0x75b5 创建 global iovad（+0xf8）；<0x75d6 为每个 dev 分配 `hpvs_iova_domain` 并保存 dev+0xef8（版本兼容字段），设置 dev+0x711/0xe61/0xe68/0x718 等映射参数；遍历 global iovad itree 对每个 iotlb 关联 dev 分配 `hpvs_iova_domain` 存 dev+0x788；失败返回 `-ENOMEM`。`vduse_degrade`（0xc02738a0, 0x19d）反向释放（版本<0x75d6 释放 dev+0xef8/+0x788 域；<0x75ad 调用 `iova_zone_degrade_030124`；<0x75b5 销毁 global iovad；清 0xc028a748）。`vduse_stage2`（0xc0273a40, 0x2b7）升级后重绑回调：devnode、sysfs attr、vq irq inject work、virtio config/notify cb、timeout handler 等。`vduse_cleanup`（0xc0273560, 0xb8）注销字符设备/class/workqueue/sysfs、销毁 iovad、释放全局对象。
- 其它：`vduse_virtio_config_cb`/`vduse_virtio_virtqueue_cb`/`vduse_vq_irq_inject`/`vduse_dev_msg_sync` 等实现 vduse virtio 队列/配置变更回调与消息同步；`hpvs_iova_domain_alloc/delete、vduse_domain_create/destroy/set_map/translate_map/map_sg/add_user_bounce_pages/...` 实现 HPvS 定制的 IOMMU 地址域与映射生命周期。

### 4.5 兼容版本表与限制

模块 rodata 明确写有兼容性提示：
- `due to vduse_domain_fops_v2,we cannot downgrade to a version less than or equal to 30152`
- `030160 is disabled, cannot upgrade or downgrade to this version`
- `due to fuse_super_ops_v2,we cannot downgrade to a version less than 30165`
- `due to iova refactor,we cannot downgrade to a version less than 30166`
- `due to fuse_req_v2,we cannot downgrade to a version less than 30500`
- `readdir_path is enabled, cannot downgrade to a version less than 30503`
- `due to fuse_file_ops_v2,we cannot downgrade to a version less than 30505`
以及 `wrong stage:%d`、`NO memory`、`hpvs_err: %s: *gv->gvp is NULL...`、`hpvs-3.5.7`。这些字符串与 `pfs_upgrade_stage`/`fuse_upgrade`/`vduse_degrade` 中的数值比较（0x75ac=30124、0x75b0=30128、0x75b5=30133、0x75c4=30148、0x75c5=30149、0x75c8=30152、0x75c9=30153、0x75cf=30159、0x75d0=30160、0x75d5=30165、0x75d6=30166、0x7725=30501、0x7727=30503、0x7728=30504）一致，显示 HPvS 多版本 ABI 兼容设计（版本号按 major*10000+minor*100+patch 编码，30507=v3.5.7）。

### 4.6 模块间协作小结

1. `hpvs_proxy` 的 `register_vs_module` 接收一个 vsm 对象（`hpvs_030507` 初始化时构造）并登记为 `curr_vsm`（或升级时 `new_vsm`）。
2. `hpvs_030507` 的初始化 ops（`init_fuse_*_ops`、`init_vduse_*_ops`、`init_virtio_fs_driver` 等）把 `hpvs_proxy` 的 `vs_*` 转发函数地址写入 FUSE/virtio/vduse 的函数表；内核回调进入 `hpvs_proxy` 的 `vs_*` 包装，再经 `vsm_begin_access` 转发到当前 `hpvs_030507` 的 FUSE/vduse 具体实现。
3. sysfs 的 `upgrade`/`freeze`/`unload` 触发 `hpvs_proxy` 状态机，状态机按 stage 调用 `hpvs_030507` 的 `pfs_upgrade_stage`、`pfs_upgrade_module` 及操作表回调（`fuse_upgrade`/`fuse_degrade`/`vduse_upgrade`/`vduse_degrade`/`pfs_gvs_upgrade` 等），完成后替换 `curr_vsm` 并释放旧模块引用。
4. `hpvs_030507` 在升级/冻结流程中反向调用 `hpvs_proxy` 的 `upgrade_is_broken`（0xc02190e0）等以检查中断/失败并中止。

---

## 5. 损坏字节模型与 hpvs_proxy 修复规则

### 5.1 观察到的损坏模型

结合 lead 汇总的全局对比（dump 与干净 BTF 同长度、0.495% 字节差值、无位移/删除，绝大多数差异为 `d[i]==t[i-2]`，少数为真值非零被置 0）以及 hpvs_proxy 实测：
- **原位单字节替换**：所有修复均为把 `0x00` 恢复为合理非零值，**不增删字节、不移位**。RIP-relative 位移目标和后续指令边界在修补后验证保持不变，避免因删 0 造成全段错位。
- **典型模式 1（函数入口 NOP）**：hpvs_proxy 有 281 个函数入口形如 `0f 1f 44 00 00 00`（内核 `ftrace` 注入的 5 字节 NOP `0f 1f 44 00 00` + 1 字节 `0x90` 对齐填充），可被零化为 `00 1f 44 00 00 00` 或尾部 `0f 1f 44 00 00 00`。干净内核（96KB 样本）中 `0f1f440000` 525 处、`0f1f44000000` 0 处，且 NOP 后首字节直接是 `48/65/53/90/41`。修复：首字节 `00->0f`（19 处）或末尾第 6 字节 `00->90`（46 处）；余下 `hpvs_proxy` 入口为 `55`（push rbp）或 `e8`（call thunk），未破坏。
- **典型模式 2（REX 前缀被零化）**：如 `00 89 ef` -> `48 89 ef`（mov rdi,rbp）、`00 8b 40 30` -> `48 8b 40 30`、`00 8b 80 ...` -> `44 8b a0 ...`（r12d）等。按目标寄存器/地址宽度选择 REX：`48`（W=1）、`44`（R=1）、`4c`（R=1,W=1）、`65`（GS segment prefix，用于 `gs:[rip+...]` canary/percpu 访问）。
- **典型模式 3（指令操作码/前缀/立即数被零化）**：如 `00 c0` -> `85 c0`（test eax,eax）；`00 44 24 XX 00 00 00 00` -> `c7 44 24 XX 00 00 00 00`（mov dword [rsp+XX],0）；`00 85 c0 74` -> `48 85 c0 74`；`00 75 ...` -> `75 ...`（jne）；`00 4c 8b ...` -> `4c 8b ...`；`00 83 ee 01` -> `83 ee 01`（sub esi,1）；`00 53` -> `53`（push rbx）；`00 f0` -> `f0`（lock prefix）；`00 be ...` -> `be imm32`（mov esi,imm）；`00 0f 8f ...` -> `0f 8f ...`（jg rel32）；函数尾 `00 -> c3`（ret）；`00 e8 ...` -> `e8 rel32`（call，例如 `vsp_resume_recv` 的 `__wake_up` 调用）。
- **典型模式 4（异常跳转/条件编译）**：判断依据包括：修补后线性反汇编无非法指令/首字节 0；RIP-relative 目标落在模块 rodata/data/预期 gs 基址；所有 call/jmp 目标落在本模块符号、内核已知函数或合法相对位移；每函数尾部与下个函数入口之间 gap 仅为 NOP padding；入口已由符号/16 字节对齐/NOP 模式确定；函数序言/尾声（push/pop、栈 canary `gs:[rip+...]` 比较、ret）自洽。
- **hpvs_030507 的 module struct/符号表损坏**：该模块 text 无 CODE 修复；但 `module` 结构字段（mem[1].size=0x10001c000、mem[3].base 错误）和 `core_kallsyms` 符号表受损：682/683 项中约 230+ 个 `st_value` 低位被清零到 `0x...00`/`0x...500`（如 `init_fuse_dentry_ops` 存 c023e600 实为 c023e610），许多 `st_name` 被清零导致名字截断/后缀（`imeout`、`e`、`atfs`、`rade`、`plit`、`dule`、`sremove` 等）或空名，`st_shndx` 混杂 0/3/5/11 不可靠。
  - 修复方法：以模块 `core_kallsyms` 的 symtab 为源，用 **(a) 16 字节对齐且入口为 NOP `0f1f44000090` 的候选地址、(b) 邻近符号地址顺序、(c) `st_size` 与候选入口间距一致性、(d) vmlinux kallsyms 交叉核对** 联合约束，迭代求解 st_value；不可靠的仅保留原值并记录。最终 682 项全部可解析（671 具名 + 11 空名/无法恢复名），修复 242 个 st_value（239 个具名 + 3 个空名），并确认 `pfs_module_exit`/`cleanup_module` 同址 0xffffffffc0275790。
  - 残余风险：st_name 截断的名字无法从字节恢复（仅能标记/保持原文），st_shndx 不可信仅作参考；符号地址映射依赖对齐/NOP/尺寸推断，可能存在个别函数边界替换（报告置信度中，已在 `hpvs_030507_syms_repaired.json` 保留 raw_value/fixed value 对照）。

### 5.2 hpvs_proxy 修复统计

- 总补丁 **208**（`hpvs_patches.json` → `modules.hpvs_proxy.patches`；TSV `hpvs_proxy_patches_all.tsv`），全部 old=0x00；补丁位置与 `hpvs_proxy_fixed2.text.bin` 对原 `hpvs_proxy.text.bin` 的 diff 完全一致（missing=0, extra=0, duplicate=0）。
- 构成：入口 65 = 首字节 `00->0f` 19 + 入口第 6 字节 `00->90` 46；函数体 143。
- 新字节分布：`0x48` 49，`0x90` 46，`0x44` 21，`0x0f` 20，`0x65` 19，`0xc7` 14，`0x8b` 9，`0xe8` 8，`0x85` 7，`0xbe` 4，`0xc3` 3，`0x53` 2，`0x89` 2，`0x75/0x4c/0x83/0xf0` 各 1。
- 置信度：207 条 `high`（语义/寄存器/对齐/调用目标均吻合）；1 条 `medium`：VA `0xffffffffc021a35d` old 00 new 85（`vsp_resume_send` 中推测的 `test ecx,ecx`）。
- `hpvs_proxy.data`、`hpvs_proxy.rodata` 未修改（0 补丁）。
- 入口 6 字节 NOP+`90` 与 `artifacts/hpvs_proxy_syms_repaired.json` 的 284 个符号入口/16 个零化值按顺序+size 修复共同构成符号映射；symbol 表原始损坏未写回 data（只生成 repaired JSON 供分析）。

### 5.3 hpvs_030507 修复统计

- 代码补丁：**0**（`hpvs_030507_code_patches.tsv` 仅表头）。审计对象：674 个唯一函数入口（648 个 NOP 入口 `0f1f44000090` + 约 10 个非 NOP 入口），线性反汇编所有函数体：首字节 0 指令 0 处、非法尾部 gap 0、RIP-relative 目标 4144 个合法（另 317 个 `gs:[rip+...]` per-CPU canary 目标属 GS 相对寻址，其 32 位 disp 指向 0x20b70 等按 GS 基址解释合法）、call/jmp/条件跳转异常 0 处、函数间 gap 均为多字节 NOP padding。
- 符号修复：见 §5.1；`hpvs_030507_symbol_repairs.tsv` 242 行（字段：index/name/raw/fixed/size/reason 等），`hpvs_030507_syms_repaired.json` 保留原始与修复值；`hpvs_030507_raw_entries.json` 为原始 683 项。
- 说明：lead 提到的 hpvs_030507 入口异常 `0f 1f 44 00 00 00 41 56` / `00 1f 44 00 00 00 41 54` 在本模块已提取 text 的符号入口审查中未触发需修复项（模块 text 入口均匀为合法 `0f1f44000090` 或非 NOP 函数序言；具体首部已逐函数审计）。若需要与其他模块一致的全模块字节核对，可用 lead 的全局 clean-BTF diff 结果交叉验证。

---

## 6. 补丁清单与产物

目录 `target_dump/analysis/hpvs/` 下产物（`artifacts/` 为修复产物、`decompiled/` 为反编译输出、`scripts/` 为脚本）：

| 文件 | 内容 |
|---|---|
| `REPORT.md` | 本报告 |
| `artifacts/hpvs_proxy_fixed2.text.bin` | hpvs_proxy.text 修复后的最终文本段（0xc000 字节；`hpvs_proxy_fixed.text.bin` 是 `repair_proxy.py` 的中间产物，已由 fixed2 取代且不纳入仓库） |
| `artifacts/hpvs_proxy_fixed.data.bin`、`artifacts/hpvs_proxy_fixed.rodata.bin` | hpvs_proxy 未修改的 data/rodata 段副本 |
| `artifacts/hpvs_proxy_synth.elf` | hpvs_proxy 合成 ELF（text/rodata/data 段 + 修复后 symtab，283 唯一函数入口；含 `.symtab`） |
| `artifacts/hpvs_proxy_analysis.elf` | 仅供 rz-ghidra 分析：在 synth 基础上将 221 处 `call __stack_chk_fail`（0xffffffff81d051b0）替换为 `0f 0b 90 90 90` 以阻止 Ghidra 跨函数合并；**非真实修复，不写入补丁清单** |
| `artifacts/hpvs_030507_synth.elf` | hpvs_030507 合成 ELF（text/rodata/data/ro_after_init 段 + 682 符号） |
| `artifacts/hpvs_030507_analysis.elf` | 同上分析辅助版（126 处 stack_chk_fail 替换） |
| `artifacts/hpvs_patches.json` | 合并补丁清单（hpvs_proxy 208 条，hpvs_030507 0 条，含 module/va/offset/old/new/confidence/where/reason） |
| `artifacts/hpvs_proxy_patches_all.tsv` | hpvs_proxy 208 条（含 VA、原/新字节、函数、原因、置信度） |
| `artifacts/hpvs_030507_code_patches.tsv` | hpvs_030507 代码补丁清单（0 条及审计说明） |
| `artifacts/hpvs_030507_symbol_repairs.tsv` / `artifacts/hpvs_030507_syms_repaired.json` / `artifacts/hpvs_030507_raw_entries.json` | 030507 符号恢复映射与原始/修复值 |
| `artifacts/hpvs_proxy_syms_repaired.json` | hpvs_proxy 符号恢复（284 有效符号 + 空项，含 16 个零化低字节修复） |
| `decompiled/hpvs_proxy_key_functions.c` | hpvs_proxy 22 个关键函数反编译（936 行） |
| `decompiled/hpvs_030507_key_functions.c` | hpvs_030507 43 个关键函数反编译（5729 行） |
| `decompiled/extra_upgrade_module.txt`, `decompiled/extra_proxy_exit.txt`, `decompiled/extra_dstruct_stage2.txt`, `decompiled/extra_fuse_gvs_stage2.txt` | 补充反编译 |
| `artifacts/proxy_body_patches_stage2.json`、`artifacts/hpvs_proxy_patches.json`、`artifacts/hpvs_proxy_syms_repaired.json` | 中间补丁与符号恢复结果 |
| `scripts/repair_proxy.py`, `scripts/repair_body_auto.py`, `scripts/repair_030507_syms.py`, `scripts/build_elf.py`, `scripts/build_030507_elf.py`, `scripts/audit_030507.py`, `scripts/audit2_030507.py`, `scripts/generate_final.py`, `scripts/x86util.py` | 可复现脚本 |
| `decompiled/hpvs_proxy_all_decompiled2.txt`, `decompiled/key1.txt`, `decompiled/key_iface.txt`, `decompiled/key2.txt` | 全量/关键反编译文本 |

部分代表性补丁（完整 208 条见 JSON/TSV）：

| VA | 模块 | 函数/位置 | 原 → 新 | 原因 | 置信度 |
|---|---|---|---|---|---|
| 0xffffffffc0219475 | proxy | entry:hpvs_smp_mb 入口第 6 字节 | 00 → 90 | 入口 NOP 后填充，干净内核 `0f1f44000090` 约定 | high |
| 0xffffffffc0219300 | proxy | entry:register_vs_module 入口首字节（共 19 处同类） | 00 → 0f | 恢复 `0f 1f 44 00 00` 多字节 NOP | high |
| 0xffffffffc0219164 | proxy | trigger_unload 序言 | 00 → 53 | 与结尾 pop rbx 对应的 push rbx | high |
| 0xffffffffc0219199 | proxy | trigger_unload | 00 → 85 | 与 c0 组成 test eax,eax，后接 0f 8f jg | high |
| 0xffffffffc02191d1 | proxy | trigger_unload | 00 → 4c | 缺 REX.W+R，恢复 mov r13,[rip+...] | high |
| 0xffffffffc02191ef | proxy | trigger_unload | 00 → 83 | 恢复 `83 ee 01` sub esi,1 | high |
| 0xffffffffc021924e | proxy | trigger_unload | 00 → 48 | 恢复 mov rdi,rbp（module_put 参数） | high |
| 0xffffffffc021a35d | proxy | vsp_resume_send | 00 → 85 | test ecx,ecx（锁递减后判断），需结合上下文 | medium |
| 0xffffffffc021af7a | proxy | vs_v_enable_vq_after_reset | 00 → 48 | mov rax,[rax+0x2f0] 缺 REX.W | high |
| 0xffffffffc021b0e0 | proxy | validate | 00 → c7 | 恢复 mov dword [rsp+?],0 的操作码 | high |
| 0xffffffffc021b317 / 31f | proxy | vs_v_bus_name | 00 → c7 / 44 | dword 清栈槽 + r12d 加载 REX.R | high |
| 0xffffffffc021b8d8 | proxy | vs_v_get_status | 00 → 48 | test rax,rax | high |
| 0xffffffffc0219575 / 95bd / 999d | proxy | 函数尾 | 00 → c3 | 恢复 ret | high |
| 0xffffffffc021a39d | proxy | vsp_resume_recv | 00 → e8 | 恢复 call __wake_up | high |
| 0xffffffffc021931?/a4e6 等 | proxy | 其余 body（c7/65/8b/85/be/e8/75/4c/83/f0/89/53） | 00 → 见清单 | 由寄存器宽度/调用目标/控制流/序言尾声判定 | high |

`hpvs_030507` 无代码补丁；符号修复示例：`init_fuse_dentry_ops` st_value `0xffffffffc023e600 → 0xffffffffc023e610`（入口 NOP 对齐验证），`virtio_fs_init_fs_context` 相关低字节修复等；全部 242 条在 TSV 中。

---

## 7. 反编译质量与仍限制

1. **模块 wrapper/init 未提取**：`hpvs_030507`、`hpvs_proxy` 的 `module->init` 指针指向已释放/复用的 init 段（不在提取的 text 内），无法从这里反编译模块加载/卸载 wrapper；只能分析 `core_kallsyms` 中保留的 init/exit 实现函数。
2. **数据段可能残留损坏**：早期记录 `hpvs_030507.data` 缺失 2 字节，但现有 extracted 文件长度完整且两处锚点自洽（见下注）；module struct 多个字段（`mem[1].size`、`mem[3]`、部分全局/链表）明显异常；未做猜测性数据修补，结构分析采用清单 VA/尺寸与符号表交叉校正。`hpvs_030507.ro_ai` 内容形态异常，未纳入代码分析。
   - **附注（2026-12-26 核实）**：对现有 `extracted/hpvs_030507.data.bin` 而言"缺失 2 字节"不成立——文件长 114688 = 0x1c000，与该段声明大小逐字节相等；且段内两处深度锚点自洽：`0xb0d8` 处 `name[]` 内联串为 `"hpvs_030507"`、`0xb658` 处 `0x0000009200000092` 与运行态 sysfs `max_user_bgreq=146`/`max_user_congthresh=146` 对上。若确实存在 2 字节缺失，应在**另一份** data dump 上，需注明来源文件以免与其他副本混用。另：跨 boot 的两份副本位移相差 0x2000/0x6000 属正常重定位，判别方法见 `modules/MODULES.md` 第 7 节。
3. **调用目标命名受限**：目标 kallsyms 导出不完整（如 `kfree`/`register_virtio_driver` 部分缺失），许多 call 目标在反编译中显示为 `func_0xffffffff...` 或日志/地址推断；报告中关键内核函数名仅对精确/语义确认的调用标注，其余保留地址。
4. **rz-ghidra 函数边界**：分析副本把 `__stack_chk_fail` 调用替换为 `ud2+nop` 后才得到正确的单函数边界；函数体内仍有间接调用/异常路径导致少量 WARNING 或类型恢复不完整（尤其是 `fuse_upgrade`、`vduse_ioctl`、`vduse_dev_ioctl`、`fuse_do_ioctl` 等大函数）。关键逻辑以线性反汇编+手工交叉验证，C 文本供阅读，编译器优化造成的变量复用/结构体字段需结合偏移理解。
5. **`hpvs_030507` 代码零化不可完全排除**：虽然对全部 674 个唯一入口的函数体做了线性/递归审计且未发现异常字节、非法指令、异常 RIP/跳转、gap 残留，但若被置零的字节恰为立即数/位移的一部分且仍解码为合法指令，审计无法察觉；由于没有干净模块副本/模块 BTF，无法进一步区分。该风险已在 §5.3 注明。
6. **入口 NOP 语义**：`hpvs_proxy` 的 46 处入口第六字节 `90` 与 19 处首字节 `0f` 修复依据是干净内核样本的入口模式与 16B 对齐；若厂商编译选项不同存在小概率偏差，但所有入口在修补后与 `st_value`/NOP/序言一致。
7. **未验证动态行为**：报告完全基于静态字节与反编译，未加载模块/未执行 ioctl/FUSE 请求；字段类型/结构布局来自指针偏移、字符串与常见内核 ABI 推断，个别字段命名/含义存在不确定性（报告中已注明）。

---

## 8. 可复现命令

全部在 `/home/zzx/kata-kernel-dump` 下执行（禁止 `mcp__rea__*`、`objdump`；不修改原始 `target_dump/modules/extracted/*.bin`）：

```bash
cd /home/zzx/kata-kernel-dump
# 1. 符号恢复（使用模块自身 core_kallsyms + 16B NOP/对齐/size 约束）
python3 target_dump/analysis/hpvs/scripts/repair_proxy.py
python3 target_dump/analysis/hpvs/scripts/repair_030507_syms.py
# 2. hpvs_proxy 入口 65 处与函数体 143 处原位修补
python3 target_dump/analysis/hpvs/scripts/repair_proxy.py          # 生成 patches.json 与中间 fixed.text
python3 target_dump/analysis/hpvs/scripts/repair_body_auto.py      # 生成 body_patches_stage2.json / fixed2.text
# 3. 文本审计（030507 0 patch；proxy diff 校验）
python3 target_dump/analysis/hpvs/scripts/audit_030507.py && \
  python3 target_dump/analysis/hpvs/scripts/audit2_030507.py
# 4. 合成 ELF 与分析辅助副本（替换 __stack_chk_fail 为 ud2+nop 仅用于函数边界）
python3 target_dump/analysis/hpvs/scripts/build_elf.py
python3 target_dump/analysis/hpvs/scripts/build_030507_elf.py
# 5. 单函数 rz-ghidra 反编译示例（body = 符号入口 + 6，跳过 0f1f44000090）
rizin -q -e scr.color=0 -c 's 0xffffffffc0219156; af; pdg' \
  target_dump/analysis/hpvs/artifacts/hpvs_proxy_analysis.elf
rizin -q -e scr.color=0 -c 's 0xffffffffc0240306; af; pdg' \
  target_dump/analysis/hpvs/artifacts/hpvs_030507_analysis.elf
# 6. 重新生成关键函数 .c / 合并清单（按脚本内函数列表）
python3 target_dump/analysis/hpvs/scripts/generate_final.py
```

验证：`artifacts/hpvs_proxy_fixed2.text.bin` 与原始 `target_dump/modules/extracted/hpvs_proxy.text.bin` 的字节 diff 应精确等于 `artifacts/hpvs_patches.json` 中 208 条；`artifacts/hpvs_proxy_synth.elf` / `artifacts/hpvs_030507_synth.elf` 的 .text 内容应分别对应修复后文本与原始 030507 文本。

---

## 9. 安全用途与风险点（基于静态行为）

- **权限面**：sysfs 升级/卸载/冻结接口与 FUSE ioctl / vduse ioctl 面向特权管理面；部分写入显式 `capable(CAP_SYS_ADMIN)`（如 congestion_threshold_write），升级状态机通过 `module_is_live`/`module_refcount`/引用计数保护模块卸载。
- **升级完整性**：跨版本迁移代码直接按版本号重解释/迁移内核对象字段（FUSE conn/backend/per-cpu 计数、vduse iova domain、fuse_conn feature 位），兼容性检查不足或失败回滚不完整可能导致类型混淆/UAF；`fuse_upgrade` 对启用特性的旧版本返回 `-EOPNOTSUPP` 并回滚，是正确性关键。
- **用户态输入**：大量 ioctl 使用 `copy_from_user`，对 size、padding、vq index、iova 对齐做校验；`vduse_dev_ioctl` 的 UMEM pin 与 global iovad 映射涉及 `pin_user_pages_remote`/地址翻译，权限校验与引用计数管理是安全核心；`fuse_do_ioctl` 页/iovec 数组有上限检查（fc->max_pages），失败路径需保证释放。
- **代码/数据损坏的证据**：hpvs_proxy 208 处零化若未修复会使 call/jmp/前缀/序言/尾声错位，导致内核执行非法指令或错误控制流；本修复只针对静态分析，不能代替真实内核加载前的字节级恢复校验。030507 符号表损坏会影响内核/加载器符号解析；本报告仅做分析映射，未改写模块文件。
- **其他**：存在自定义 tracepoint（`fuse_request_end`/`fuse_request_hang`/`vduse_msg_timeout`/`vduse_dev_timeout` 后缀 `_030507`）和大量 `printk` 日志，便于审计；字符串包含内部源码路径 `/data.system.ste.virtualization.bytevs_1.0.0.373/build/proxy/main.c`。

---

## 10. 交付/核对备忘

- 原 dump 未修改；所有产物位于 `target_dump/analysis/hpvs/{artifacts,decompiled,scripts}/`。
- hpvs_proxy：208 条单字节原位补丁，全为 0x00 恢复；入口 65 + 函数体 143；1 条中等置信度（0xffffffffc021a35d: 00->85），其余高置信度。
- hpvs_030507：0 条代码补丁；242 个 st_value 符号修复 + 11 个空名/无法恢复名保留；module struct 偏移纠正为 data 0xb0c0（VA 0xffffffffc02820c0）。
- 两个模块的 `module->list` 互相指向，证实同属 HPVS 系统；`hpvs_proxy` 提供稳定 `vs_*` 转发与热升级状态机，`hpvs_030507` 提供 FUSE/virtiofs/vduse/PFS 实现及升级回调。
- 已知限制：init 段不可见、ro_ai 内容异常、data 2 字节缺失位置未知、module 字段损坏、030507 代码潜在的合法指令级零化无法排除、部分调用目标名字未解析、大函数反编译存在优化导致的可读性问题。
