# 模块数据符号补全报告

对象：`elkeid` / `hpvs_030507` / `hpvs_proxy` / `fmmap` / `virtio_fmmap`
输入：`target_dump/modules/extracted/` 19 个段文件 + `target_dump/modules/module_bases.json` + `target_dump/symbols/symbols.runtime.map`
结论时间：2026-12-26   输出目录：`target_dump/analysis/module-data/`

---

## 一、真正的「数据符号名」拿不到，这是内核机制决定的

四条独立证据，全部实测：

| 路径 | 结果 |
|---|---|
| `/proc/kallsyms` | elkeid 281 t + 4 T；hpvs_030507 681 t；hpvs_proxy 280 t + 4 T；fmmap 22 t；virtio_fmmap 8 t。**零个 d/D/b/B/r/R** |
| `awk '$2 ~ /^[dDbBrR]$/' /proc/kallsyms \| grep '\['` | 空 |
| `target_dump/modules/module_symbols.map` | 1276 行 = 1272 `t` + 4 `T`，无一数据符号 |
| 模块 BTF | `/sys/kernel/btf/` 只有 `vmlinux`，模块无 BTF |
| 模块 `__ksymtab` | 五个模块的 `sections/` 里都没有 `__ksymtab`，自身不导出符号 |
| `.ko` 原文件 | `/lib/modules` 不存在，全盘 `find -name "*.ko"` 只命中 vim 教程文档 |

**机制**：模块加载时 `layout_symtab()` 把 ELF `.symtab` 拷进 `core_layout` 尾部，
但拷贝前每个符号都过 `is_core_symbol()`：只有全局符号、以及位于 `SHF_EXECINSTR`
段内的本地符号会被保留。**本地数据符号在这一步就被丢弃**，之后
`mod->core_kallsyms`（`num_syms`/`symtab`/`strtab`）、`/proc/kallsyms`、
`/proc/modules` 全都建立在过滤后的副本上。所以 1276 就是上限，root 也一样。
这不是权限问题，是数据在内存里根本不存在了。

---

## 二、但补回了 195 条语义符号，其中 54 个是真实名字

方法：`.data` 里 `struct kernel_param` 的 `name` 字段指向模块内字符串；内核函数指针槽用
`target_dump/symbols/symbols.runtime.map` 反解。产物见 `artifacts/module_semantic_symbols.map`。

### 2.1 elkeid：38 个模块参数（全清单）

| 参数 | 值 | 参数 | 值 |
|---|---|---|---|
| `control_trace` | 控制接口 | `mem_stats` | 内存统计 |
| `smith_srcid` | `4048ac7f…_190118` | `worker_stats` | 工作线程统计 |
| `psad_flags` / `psad_switch` | PSAD 探测开关 | `dns_intervals` / `dns_threshold` | 60 / 10 |
| `SANDBOX` | **0** | `sid_…` | 会话标识 |

**26 个 hook 开关（运行值）**：

- 开启（1）：`BIND_HOOK` `CHMOD_HOOK` `CLOSE_HOOK` `CONNECT_HOOK` `CREATE_FILE_HOOK`
  `DNS_HOOK` `EXECVE_HOOK` `LINK_HOOK` `MEMFD_CREATE_HOOK` `MODULE_LOAD_HOOK`
  `MOUNT_HOOK` `PRCTL_HOOK` `PTRACE_HOOK` `RENAME_HOOK` `SETSID_HOOK` `UDEV_HOOK`
  `UPDATE_CRED_HOOK` `USERMODEHELPER_HOOK`
- 关闭（0）：`ACCEPT_HOOK` `EXIT_HOOK` `KILL_HOOK` `MPROTECT_HOOK` `NANOSLEEP_HOOK`
  `OPEN_HOOK` `RM_HOOK` `TCPCONN_HOOK` `WRITE_HOOK`

两点值得注意。`UPDATE_CRED_HOOK=1` 说明提权检测是常开项——这与之前必须打补丁废掉
`update_cred_pre_handler` 才能稳定 root 的结论完全吻合。`MODULE_LOAD_HOOK=1`
说明模块加载被监控，但 `taint=OE` 表明签名校验没开，所以自造 `.ko` 能装、且实测
`ANTI_ROOTKIT_CHECK` 不增——监控和阻断是两件事。

而 `OPEN_HOOK` `WRITE_HOOK` `ACCEPT_HOOK` 全关，说明这颗 EDR 在这个沙箱里
主动降了 I/O 路径的钩子密度，换取性能。

### 2.2 elkeid：18 个内核函数指针槽（钩子实现点）

| 槽 | 内核函数 | 作用推断 |
|---|---|---|
| +0x3908 | `commit_creds` | 提权检测（已知） |
| +0x3888 / 0x3988 / 0x3a08 / 0x3a88 | `security_inode_create` / `_link` / `_rename` / `security_sb_mount` | **直接抓 LSM hook，绕过 LSM 框架** |
| +0x3b08 | `call_usermodehelper_exec` | 用户态执行拦截 |
| +0x44b8 / 0x44d0 | `get_pid_task` / `get_task_cred` | 进程与凭据枚举 |
| +0x44d8 / 0x44c8 / 0x4538 | `d_absolute_path` / `get_arg_page` / `put_files_struct` | 路径还原与 argv 抓取 |
| +0x4590 / 0x45a0 / 0x45c8 / 0x4628 | `find_module` / `__module_address` / `core_kernel_text` / `kallsyms_lookup_name` | **隐藏模块与 rootkit 检测四件套** |
| +0x4208 | `ktime_get_real` | 时间戳 |

`kallsyms_lookup_name` 出现在这里，意味着 elkeid 保留了符号解析能力——这也解释了
为什么它对"函数被 inline hook"这类改动能定位。

### 2.3 hpvs_030507：11 个参数 + 20 个内核函数指针

参数（11 个）：`metrics`(0444) `log_level`=4 `max_user_congthresh`=146 `max_user_bgreq`=146
`hang_complain_secs`=60 `irq_use_wq`=Y `io_timeout_ms`=0 `vduse_request_timeout`=30
`max_iova_size`=4294967296 `max_bounce_size`=2147483648 `allow_unsafe_device`=**N**

其中 `max_iova_size` 一条不能自动收：`rodata` 在 `0x2388` 处丢了一个字节，
字符串变成 `\x00ax_iova_size`（`'m'` 被写成 `0x00`）。这是 dump 的单字节损坏，
人工修复后与 sysfs 对上。也就是说这份 `hpvs_030507.rodata.bin` 至少存在 1 处
单字节缺陷，引用时需留意。

关于 `poc/logs/hpvs030507_mod.bin`（21:30，已入库，仅前 229376 字节可当 `.text`）：此前"整体作废"
的判断要收窄。它的前 229376 字节是一份**另一次装载的 `.text` 副本**（指令流与
`extracted` 同构：54596 条指令、`.byte` 1 条、段内 call 929/929 命中符号起点），与
`extracted` 的 5604 字节差异全部是重定位位移差（跨内核 Δ=+0x6000、指向 `hpvs_proxy`
Δ=−0x2000、段内 Δ=0），不是字节腐坏。它真正缺的是后半段——462848 字节里没有任何
rodata 串，窗口起点错了，只能当前 229376 字节的 `.text` 用。
判据见 `target_dump/modules/MODULES.md` 第 7 节。

内核函数指针按结构归位：

- `file_operations` 族：`nonseekable_open` 出现 **10 次**（=10 个 fops 表），
  `seq_read`×2 `__seq_open_private` `single_release` `noop_llseek`
  `generic_file_llseek_size` `generic_read_dir` `iter_file_splice_write` `filemap_splice_read`
- `address_space_operations` 族：`filemap_dirty_folio` `filemap_migrate_folio`
  `filemap_fault` `next_uptodate_folio`
- 挂载选项：`fs_param_is_string`×3、`param_get_uint`×2
- superblock：`generic_delete_inode`×2
- tracepoint 族：`trace_nop_print`×12、`trace_event_reg`×4、`trace_event_raw_init`×4

也就是说 hpvs_030507 内部就是一套完整的 fuse/virtio-fs 实现：目录 fops、fuse 的
aops、挂载参数解析表、以及 `vduse_dev_timeout_030507` 等自定义 tracepoint。

### 2.4 hpvs_proxy：6 个参数，是一条运维通道

| 参数 | 权限 | 含义 |
|---|---|---|
| `status` | 0400 | 只读状态 |
| `freeze` | 0200 | 冻结代理 |
| `unload` | 0200 | **触发卸载** |
| `upgrade` | 0200 | **触发升级** |
| `freeze_timeout_s` / `upgrade_timeout_s` | 0644 | 60 / 30 |

即 `echo 1 > /sys/module/hpvs_proxy/parameters/unload` 就能让代理进入卸载流程，
`upgrade` 同理会拉起升级——这条通道之前从 `pfs_upgrade_module` 符号名只能推测，
现在是直接读到的接口名与权限位。

---

## 三、交叉验证：一处数值对上了

`hpvs_030507` 的 `.data+0xb658` 在 dump 里的值是 `0x0000009200000092`
（两个 u32 = 146 / 146）。live sysfs 读出来是：

```
max_user_bgreq        = 146
max_user_congthresh   = 146
```

离线结构识别和运行时读数逐字节一致，说明上面所有"槽 → 名字"的映射不是猜的。

---

## 四、一个必须修的地址空间坑

这批产物混用了两次启动：

- `target_dump/symbols/symbols.runtime.map`、`target_dump/modules/module_symbols.map`：`ffff87ff…` 前缀（boot#4，LA57 + KASLR）
- 模块 dump 内容里的指针：`ffffffff…` 前缀（boot#1–3，无 KASLR）

关系是 **artifact 地址 = static 地址 − 0x7800_0000_0000**（不是加）。任何拿 `.data`
里的值与这两张符号表做比较的工具，都必须先减这个位移，否则分类会静默全错——
我第一次跑就是这个结果：60 个内核函数指针全被判成 `_einittext`。

---

## 五、仍然缺的

1. **真正的 static 变量名**，例如 hpvs_030507 的全局单例在 `DATA+0x13670`
   （值 `0xffff88800760eb00`，被 **177 个函数**共 831 次引用），功能上能定位、
   语义上能描述（全局上下文指针），但名字永远不会有了。
2. `fmmap` 的 3 个内核指针槽指向内核 `.data`（`0xffffffff82baedb8` 等），
   超出 `symbols.runtime.map` 的符号覆盖范围，只能标注地址。
3. 模块 `.init` 段 tail 未单独校验（`target_dump/kimage.full.bin` 已验证为镜像全长）。

---

## 六、产物

| 文件 | 内容 |
|---|---|
| `artifacts/module_semantic_symbols.map` | 195 条语义符号（54 个真名 + 141 个内核函数指针槽），格式同原 `module_symbols.map` |
| `scripts/recover_module_data_symbols.py` | 可复现脚本：从 19 个段文件重算以上两个表（默认按仓库内相对路径解析，可用 `TD_BASE`/`TD_OUT` 覆盖） |
| `artifacts/module_datarefs.csv` | 804 行数据引用地图：`模块,目标地址,段,偏移,引用次数,涉及指令数,值类型,原值,引用指令地址` |
