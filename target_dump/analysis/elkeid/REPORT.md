# Elkeid LKM 模块（elkeid.ko）行为分析与损坏字节定点修复报告

日期：2026-12-18   分析对象：`target_dump/modules/extracted/elkeid.{text,data,rodata,ro_ai}.bin`（目标内核 6.6.95.bck.4-rc6-amd64，GCC 12.2.0 构建）
输出目录：`target_dump/analysis/elkeid/`

## 0. 结论摘要

- 目标是一个内核态 EDR/HIDS 驱动（Elkeid LKM，开源参照 `pandaychen/elkeid_fork`，v1.9.1.9 分支，commit `c2f2111eb86db71372d0118aea89699d425e6d1c`），负责：kprobe/kretprobe/tracepoint 事件采集、进程/文件/网络/DNS/凭证/模块加载等行为上报、per-CPU trace ring buffer、`trace_pipe` 匿名 fd 读取、白名单/规则/镜像哈希过滤、PSAD 网络放行、anti-rootkit 隐藏模块与 hook 扫描。
- 目标二进制相对公开源码有定制：`trace_get_control` 会将当前进程信息填入 0x90 字节 `trace_instance`、维护 `trace_list`/`g_trace_open_count`；`trace_set_control` 增加 `O` 前缀调试打印；`smith_is_trusted_agent` 增加 `capable(CAP_SYS_MODULE)`（cap 16）与 4 项 comm 白名单；`filter_ioctl_internal` 中 allowlist/规则结构较源码更新，含 KMP next 表。
- 重要细节：目标镜像内版本字符串不是源码的 `1.9.1.9`，而是字面量 `LKM_VERSION`（data VA `0xffffffffc02d22a0` 和 rodata 格式串 `0xffffffffc02e507b`）。这很可能是构建时占位符未替换；行为分析以二进制为准。
- 损坏模型：**固定长度、原位字节替换**，无插入/删除或整体位移。绝大多数坏字节为 `0x00`，另有少量非零字节被替换（如 RIP 位移、立即数高位）。修复按 `VA + 原字节 + 新字节 + 原因 + 置信度` 记录，共 **663** 条有效补丁：`high` 661 条、`med-high` 1 条、`medium` 1 条；其中 10 条为“原字节非 0x00”的修正。
- 已对关键函数完成紧闭环线性反汇编验证并生成 32 个 Ghidra/rz-ghidra 反编译文件；重点函数 `filter_ioctl_internal`、`trace_read_pipe`、`trace_get_control`、`trace_set_control`、`filter_store`、`filter_exit`、`anti_rootkit_worker` 等已可完整解码。
- 仍有未修复坏点：主要集中在大量通用 hook print handler、ring buffer 内部函数、以及少数枚举/清理辅助函数；详见第 8 节限制说明。

## 1. 目标与环境定位

- 段布局（已知且由符号表/引用验证）：
  - `.text`：VA `0xffffffffc02b1000`，size `0x20000`；
  - `.data`：VA `0xffffffffc02d2000`，size `0x8000`；
  - `.rodata`：VA `0xffffffffc02db000`，size `0xc000`；
  - `.ro_after_init`：VA `0xffffffffc020c000`，size `0x1000`；
  - `struct module` VA `0xffffffffc02d5d00`；core_kallsyms：`symtab=0xffffffffc02d6630`、`num_symtab=282`、`strtab=0xffffffffc02d80a0`、`typetab=0xffffffffc02d966d`；exit `0xffffffffc02d0cb0`（`kprobes_exit`，也是 `cleanup_module`）。
- 使用干净 BTF（`target_dump/btf_sysfs.bin`，sha256 `72854f4a...`, 5,749,752 字节）确认的 `struct module`：size `0x4c0`；`state@0`、`list@8`、`name@0x18`、`init@0x138`、`mem@0x140`、`arch@0x338`、`taints@0x360`、`core_kallsyms@0x390`、`exit@0x498`、`refcnt@0x4a0`。`struct module_memory` size `0x48`：`base@0`, `size@8`, `mtn@0x10`；`mem[t] = mod + 0x140 + t*0x48`（t=0..3 为 core text/data/rodata/ro_after_init，t=4..6 init 类型加载后可能释放）。
- 模块自身 kallsyms 原始符号表已解析；`symbols.json` 保留并修复了 25 个损坏的 `st_name` 以及 4 个损坏的 `st_value`（`psad_get_params`、`drvstats_set_params`、`get_process_socket.constprop.0`、`psad_ip6_clear`）。合成 ELF 中所有 text 内 `st_size>0` 符号的 `st_info` 低 4 位改为 `FUNC(2)` 以便 Ghidra 识别。
- 符号表有两个可疑重叠值仍需注意：`0xffffffffc02b7c00` 同时对应 `smith_trace_proc_exec` 与 `smith_fget_raw`；`0xffffffffc02bbc00` 同时对应 `security_path_rmdir_pre_handler` 与 `security_path_unlink_pre_handler`。本报告不依赖这两个重叠符号做精确函数边界判断。

## 2. 损坏字节模型、修复规则与校验

### 2.1 损坏模型

先前“多出的 0x00 应删除”的提示不适用于本镜像。直接对比与 BTF 复核表明：文本长度保持不变，损坏表现为某一固定偏移处的字节被错误读出/写入，绝大多数变成 `0x00`，少数为其他字节。典型形态：

1. **NOP/对齐字节被零化**：函数入口常见 6 字节序列 `0f 1f 44 00 00 90`，损坏时变成 `00 1f 44 00 00 00` 或 `0f 1f 44 00 00 00`；5 字节 NOP `0f 1f 44 00 00` 后原本常跟单字节 `0x90`，其位置不能被删除。
2. **指令首字节/REX 前缀被零化**：如 `41 57`（push r15）变 `00 57`、`48 89/8b/test` 变 `00 89/8b/test`、`4c 8d/89` 变 `00 8d/89`、`83 ff xx`（cmp edi,imm8）变 `00 ff xx`、`0f 84/85/8e/8f` 条件跳转变 `00 84/...` 或前缀字节被零化。
3. **RIP-relative 位移字节损坏**：如 `0xffffffffc02b11d3` 原为 `be`、应为 `10`，使 `mov esi,0x1000` 的立即数恢复；又如 `0x2cb95c/0x2cb960` 区域，真正的指令是 `mov rdi,[rip+0xa878]` 指向 `g_trace_ring`，随后 `0x2cb960` 的 `00` 应补为 `be`（`mov esi,0x58`），而不是改前一条指令的位移字节。
4. **立即数/位移高位被替换**：如 `mov eax,0x20` 被损坏成 `mov eax,0x200020`（`0x2ceb2d=00`、`0x2cec3f=00` 等）。

### 2.2 修复规则（按置信度从高到低）

1. 只用符号入口、控制流闭环、RIP 相对目标、16 字节对齐、已知常量/字符串交叉验证；**不移动任何字节**。
2. NOP 入口：`00 1f 44 00 00 00` → `0f 1f 44 00 00 90`；`0f 1f 44 00 00 00` → `0f 1f 44 00 00 90`。
3. 入口首字节为 `00` 时，根据后续指令/寄存器恢复常见前缀：`41`(push r15)、`55`(push rbp)、`48`/`4c`(REX.W/REX.WR)、`0f` 等；必须验证尾部 epilogue 与寄存器配对。
4. 条件跳转/调用/REX/opcode 的首字节为 `0x00` 时，结合目标地址、分支闭环和邻近指令恢复 `0f 8x`、`e8`、`48/49/4c/4d`、`83`、`84/85` 等。
5. RIP 相对操作数：把目标解析到已知全局/字符串/符号；例如 `filter_ioctl_internal` 的两处指针均指向 `0xffffffffc02d6618`（argv allowlist root），说明当前指令对齐正确，修复必须保持位移与指令长度。
6. 对非零原字节的修改逐条人工验证，标为 `med-high`/`medium` 或在清单中明确标注；最终 10 条非零原字节补丁见 `patch_list.csv`。

### 2.3 统计与关键验证

- 有效补丁：663；`high` 661，`med-high` 1（`0x2b11d3: be→10`，恢复 `mov esi,0x1000`），`medium` 1（`0x2cc53e: 00→90`，`lea` 前的单字节对齐 NOP）；跳过 no-op 9 条。
- 关键函数补丁数（按函数边界归属）：`filter_ioctl_internal` 100、`anti_rootkit_worker` 70、`filter_ioctl` 37、`trace_read_pipe` 13、`trace_get_control` 12、`filter_store` 10、`filter_exit` 8、`rule_check` 7、`trace_ioctl_pipe` 6、`del_all_execve_argv_allowlist` 6、`find_hidden_module` 5、`psad_ip6_clear` 5、`image_md5_enum` 5、`print_argv_allowlist` 5、`print_execve_allowlist` 5、`del_all_execve_exe_allowlist` 5、其余补丁分配在 `trace_release_pipe`/`trace_set_control`/`psad_ip4_clear`/`rule_enum`/`image_md5_*` 等。
- 关键示例：
  - `0x2cccf0` 区域：修复后 `48 8b 15 12 99 00 00 00` → `mov rdx,[rip+0x9912]`，目标 `0xffffffffc02d6618`；`48 8d 05 08 99 00 00 00` → `lea rax,[rip+0x9908]`，同一目标，验证 aligned 与语义均成立。
  - `trace_set_control@0x2b10c0`：入口 `00 1f 44 00 00 00` → `0f 1f 44 00 00 90`；`0x2b11d6` `00→5d` 恢复 `pop rbp`。
  - `trace_get_control@0x2b1250`：入口 NOP 修复后，`0x2b12ee` `00→83` 得 `or dword ptr [rax+0x14],1`（`filp->f_mode |= FMODE_READ`）；`0x2b12f7` `00→e8` 得 `call get_unused_fd_flags`。
  - `smith_is_trusted_agent@0x2d0680`：`0x2d06b9` `00 10→eb 10`，恢复跳到第一次 `strcmp` 的 `jmp`。
  - `anti_rootkit_worker@0x2cb450`：`0x2cb960` `00→be`（`mov esi,0x58`），`0x2cb9ff` `00→be`（`mov esi,0x58`）；此两处修复确保 `tb_lock_reserve` 的 `g_trace_ring` 与事件长度正确。

## 3. 初始化与退出流程

公开参照 `init.c` 与目标反汇编相符：

```text
module_init(kprobes_init)
  __mod_entry[0] filter
  __mod_entry[1] trace
  __mod_entry[2] anti_rootkit
  __mod_entry[3] kprobe_hook
module_exit(kprobes_exit) 逆序调用各 exit（filter → trace → anti_rootkit → kprobe_hook）
```

- `kprobes_exit@0xffffffffc02d0cb0`：从数组末尾 `0x2d4500` 到 `0x2d44e0` 逆序取出 initcall 结构并调用其 `exit`；数组共 4 项。
- 初始化顺序：`filter_init` 初始化 allowlist/RB 树/规则/PSAD 过滤等全局对象；`print_event_init` 解析内核符号、分配 `g_trace_ring = tb_alloc(RB_BUFFER_SIZE, TB_FL_OVERWRITE)`；`anti_rootkit_init` 解析 `sys_call_table`、`core_kernel_text`、`module_mutex`、`module_kset`、`idt_table`、`__module_address`、`find_module`、`kallsyms_lookup_name` 等并启动工作线程；`kprobe_hook_init` 初始化符号表、systemd namespace、延迟 put worker、hook/tracepoint。
- 退出：`filter_exit` 清空 allowlist/RB 树与规则/哈希/PSAD 表，必要时 `rcu_barrier`；`print_event_exit` 释放 ring；`anti_rootkit_exit` 停止 worker；`kprobe_hook_exit` 注销 kprobe/kretprobe/tracepoint/netfilter/USB notifier 等。
- 注：目标模块 `exit` 符号同时呈现为 `kprobes_exit` 与 `cleanup_module`（0x2d0cb0），属模块别名。

## 4. 关键数据结构与全局表

### 4.1 `trace_instance`（目标 0x90 字节）

由 `trace_get_control` 的 `kzalloc(0x90)` 分配、`trace_set_control`/`trace_read_pipe`/`trace_release_pipe` 访问：

| 偏移 | 含义 |
| --- | --- |
| +0x00/+0x08 | `trace_list` 链表 next/prev（互锁 `0xffffffffc02d5180`） |
| +0x10 | `tb_ring *ring`（= `g_trace_ring` @`0x2d61d8`） |
| +0x18 | 当前 `tb_event *event` |
| +0x20..+0x2f | 进程 `comm` 拷贝（2 个 qword） |
| +0x30..+0x68 | uts nodename 拷贝（8 个 qword，64 字节） |
| +0x70 | `pid`（u32，来自 `current+0x520`） |
| +0x78 | `lost_events`（传给 `tb_peek/tb_consume` 的 u64 指针） |
| +0x80 | 下一次读取的 CPU 编号（u32） |
| +0x88 | 时间戳 `ts`（u64，传给 `tb_peek/tb_consume`） |

全局：`g_trace_ring@0xffffffffc02d61d8`；`trace_list` 头 `0xffffffffc02d5170`（尾/辅助 `0x2d5178`）；锁 `0x2d5180`；`g_trace_open_count@0x2d61e0`；可信 agent 名单 `agents@0x2d5140`（4 项：`driver`、`rst`、`elkeid-amd64`、`elkeid-arm64`，随后 NULL）；`trace_pipe_fops@0x2d4560`。

### 4.2 Ring buffer 与事件格式

- `struct tb_event`（`trace_buffer.h`）：4 字节头 `type_len:5, time_delta:27`，后跟 `array[]`；type 0..28 为 data，29 padding，30 time_extend，31 time_stamp。
- `struct tb_stat`（0x70 字节，`TRACE_IOCTL_STAT` 返回）：`num_cpu_rings`, `overwritable/flags`, 6 个统计计数字段（produced/rejected/discarded/dropped/overwritten/consumed events），6 个对应 size 字段，`max_event_size`。
- anti-rootkit 事件使用 0x54/0x58 字节记录：事件头 qword@+0x08 低 32 位为总长度、高 32 位为类型/版本字段；qword@+0x10 低 32 位为 payload 偏移（0x1c 或 0x20），高 32 位为 xid；+0x18 子系统/子类型；+0x1c 为 syscall 号或中断号/名字偏移；名字区最长 0x38 字节。

### 4.3 `filter_ops` 与白名单/规则结构

`struct filter_ops g_flt_ops` 位于 `0xffffffffc02d5c80`：
`exe_check@0, argv_check@8, hash_check@0x10, rule_check@0x18, ipv4_check@0x20, ipv6_check@0x28, ioctl@0x30(0x2d5cb0), store@0x38(0x2d5cb8)`。

全局地址：
- image hash RB 树根 `0x2d65d8`、锁 `0x2d65f8`；
- exe allowlist RB 树根 `0x2d65d0`、锁 `0x2d65f0`、计数/上限相关 `0x2d6614`；
- argv allowlist RB 树根 `0x2d6618`、锁 `0x2d6600`、计数/上限相关 `0x2d6610`；
- 规则 hlist 头 `0x2d65d0`（与 exe allowlist 共享地址区域，需按函数上下文理解）、`0x2d6620`（哈希/清理辅助）；
- PSAD ipv4 表 `0x2d65e8`、ipv6 表 `0x2d65e0`；
- anti-rootkit：`core_kernel_text@0x2d6590`、`g_worker@0x2d6598`、`get_module_from_addr@0x2d65a0`、`mod_lock@0x2d65a8`、`mod_kset@0x2d65b0`、`find_module@0x2d65b8`、`idt_table@0x2d65c0`、`sys_call_table@0x2d65c8`。

协议结构（`include/trace.h`，packed）：
- `image_hash_t`：`u64 size; u16 hlen; char id[6]; union hash[16]`，总 0x20 字节；
- `exe_rule_flex_t`：`u16 size; u16 nitems; char id[8]; exe_rule_item_t items[4] (每项 u16 off,len)`，后接 `data[]`；总头 0x1c 字节；
- `rule_node`（内核内部）：`hlist_node link@0`；`id[8]@0x10`；`items[4]@0x18`（每项 0x14 字节：`next@0`, `item@8`, `size@0x10`, `align@0x12`）；`nitems@0x68`；`size@0x6a`；`data@0x6c`；
- `psad_ip_list`：`u32 type (4/10); u32 nips; u32 ips[]`；
- `exe_item`：`char *item; int16_t size`。

## 5. 对外接口与协议

### 5.1 `control_trace` 模块参数（sysfs，0600）

- `trace_set_control(kp->name, val)`：
  1. 非 `control_trace` 名称直接返回 0；
  2. 从 `val` 开头最多扫描 0x1000 字节，用 ctype 表 bit 0x20 跳过空白；
  3. 若首非空白字符为 `'O'`：进入调试分支，获取 `trace_list` 锁，`printk("trace proc_entry opened %d times:")`，遍历 `trace_list` 打印 `%6d: %u %16s %s\n`（序号、`ti+0x70`、`ti+0x20` comm、`ti+0x30` nodename），比较实际遍历数与 `g_trace_open_count`，不一致打印 `inconsistent values`，释放锁后返回 0；
  4. 否则检查 `smith_is_trusted_agent(agents)`，失败返回 0；成功 `tail-jmp g_flt_ops.store(val, 0x1000)`（即 `filter_store`）。
- `trace_get_control(val, kp->name)`：
  1. 非 `control_trace` 返回 0；
  2. 若 `smith_is_trusted_agent(agents)` 为真：`kzalloc(0x90)` 构造 `trace_instance`，挂入 `trace_list` 并递增 `g_trace_open_count`，`anon_inode_getfile("trace_pipe", trace_pipe_fops, ti, O_RDWR|O_CLOEXEC)`，设置 `filp->f_mode |= FMODE_READ`（`or [filp+0x14],1`），`get_unused_fd_flags(0x80002)`，`fd_install`，`__module_get(THIS_MODULE)`，最后返回 `KMOD: LKM_VERSION PIPE: <fd>\n`；分配/文件/fd 失败走清理路径并返回错误/0；
  3. 不信任：返回 `scnprintf(val, 0x1000, "%s\n", g_control_trace)`，`g_control_trace` 在 `0xffffffffc02d22a0`（当前内容 `LKM_VERSION`）。

### 5.2 `trace_pipe` 匿名 inode 文件操作

- `trace_pipe_fops@0xffffffffc02d4560`：read=`trace_read_pipe@0x2b1610`，release=`trace_release_pipe@0x2b1020`，unlocked_ioctl=`trace_ioctl_pipe@0x2b1460`。
- `trace_read_pipe`：全局 `g_trace_lock` 下；`fatal_signal_pending(current)` 则直接退出；`ti=filp->private_data` 为空返回 `-EBADF`；ring 未开启返回 0；等待 `trace_wait_pipe`（非阻塞返回 `-EAGAIN`，否则 unlock 后 `tb_wait` 再 lock）；`trace_is_empty` 则返回；循环 `trace_peek_entry` 轮询 CPU → 写入 `ti+0x18` event、`ti+0x80` cpu、`ti+0x88`/`ti+0x78` 时间戳/lost；`tb_event_size` 校验；`copy_to_user`；`tb_consume`；`ti->cpu += 1`；累计长度，剩余不足 32 字节退出。返回读取字节数。
- `trace_release_pipe`：`ti=file->private_data`；空返回 `-EBADF`；`tb_wake_up(ti->ring)`；锁 `0x2d5180` 后从 `trace_list` `list_del`（`list_del` 校验失败不写 poison；成功后写 `LIST_POISON1/2`），`g_trace_open_count--`，清空 `file->private_data`，`kfree(ti)`，解锁，`module_put(THIS_MODULE)`，返回 0。
- `trace_is_empty`：遍历 possible CPU，调用 `tb_empty_cpu(ring,cpu)`；任一非空返回 0，全空返回 1。

### 5.3 ioctl 协议（`trace_ioctl_pipe`）

| cmd | 语义 |
| --- | --- |
| `0xd00dbef0` (TRACE_IOCTL_STAT) | 在栈上清零 0x70 字节 `tb_stat`，调用 `tb_stat(ti->ring,&stat)`，做 `access_ok`/`copy_to_user`，成功返回 0x70 字节，失败 `-EFAULT` 等 |
| `0xd00dbef1` (TRACE_IOCTL_FORMAT) | 读用户 8 字节 header `{u32 size,u32 nids}`，`size>=8` 后遍历 51 项 `g_sd_events`（表起始 `0xffffffffc02d4680`，步长 0x10），计算总长、写回 `{size,total}`，逐项复制描述符给用户；返回总大小；校验失败 `-EINVAL` |
| `(cmd & 0xffffff00) == 0xd00dbf00` | `g_flt_ops.ioctl(cmd, arg)`（命令低 8 位是 filter 子命令） |
| 其他 | `-EINVAL` |

### 5.4 filter 命令表（`filter_ioctl` / `filter_store` / `filter_ioctl_internal`）

`filter_ioctl(cmd, user_buf)` 先把 `cmd` 减去 `0xd00dbf00`（低 8 位仍为子命令；<=0 直接 `-EINVAL`）；`filter_store(buf,len)` 从左跳过空白，`cmd = *buf`，`buf++`。

| 子命令 | 字符 | 输入长度/格式 | 行为 |
| --- | --- | --- | --- |
| 0x46 (70) | F | 字符串，去首尾空白 | ADD_EXECVE_EXE_ALLOWLIST：分配 0x30 节点，保存字符串、长度、hash，插 RB 树；重复 `-EALREADY` |
| 0x59 (89) | Y | 字符串 | DEL_EXECVE_EXE_ALLOWLIST：按 hash 在 RB 树查找并删除 |
| 0x71 (113) | q | 无 | DEL_ALL_EXECVE_EXE_ALLOWLIST：递归清空 exe RB 树并把 limit 置 0 |
| 0x7a (122) | z | 字符串 | EXECVE_EXE_CHECK：`hash_murmur_OAAT64` 后检查 allowlist，`printk("[ELKEID DEBUG] execve_exe_check: %d %s\n")` |
| 0x2a (42) | * | 无 | PRINT_EXE_ALLOWLIST：打印 exe allowlist |
| 0x2b (43) | + | 无 | PRINT_ARGV_ALLOWLIST：打印 argv allowlist |
| 0x4a (74) | J | 字符串 | ADD_EXECVE_ARGV_ALLOWLIST：同 exe，插 argv RB 树 |
| 0x6d (109) | m | 字符串 | DEL_EXECVE_ARGV_ALLOWLIST：按 hash 删除 argv 节点 |
| 0x6e (110) | n | 无 | DEL_ALL_EXECVE_ARGV_ALLOWLIST：清空 argv RB 树 |
| 0x7d (125) | k | 字符串 | EXECVE_ARGV_CHECK：检查 argv allowlist，`printk("[ELKEID DEBUG] execve_argv_check: %d %s\n")` |
| 0x41 (65) | A | 0x20 字节 `image_hash_t` | IMAGE_MD5_ADD：分配 0x38 节点，复制 hash/size/id，写锁 RB 插入；重复 `-EALREADY` |
| 0x42 (66) | B | 0x20 字节 | IMAGE_MD5_DEL：RB 查找并删除 |
| 0x61 (97) | a | 无 | IMAGE_MD5_CLR：清空 hash RB 树 |
| 0x63 (99) | c | 0x20 字节 | IMAGE_MD5_CHK：查镜像哈希，命中回填 id |
| 0x45 (69) | E | 无 | IMAGE_MD5_ENUM：遍历并打印 MD5 项 |
| 0x62 (98) | b | 前 2 字节 `u16 size`，数据 `exe_rule_flex_t` | IMAGE_EXE_ADD：校验 `0x1c < size <= 0x3fff`、`size <= len`、`nitems==4`、各项 off/len 边界；分配 `0x6c+3*next` 节点，生成 KMP next 表，hlist 插入；重复 id `-EALREADY` |
| 0x44 (68) | D | 8 字节（id） | IMAGE_EXE_DEL：按 8 字节 id 删除规则 |
| 0x43 (67) | C | 无 | IMAGE_EXE_CLR：清空规则列表 |
| 0x64 (100) | d | 8 字节（id） | IMAGE_EXE_CHK：按 id 检查规则 |
| 0x65 (101) | e | 无 | IMAGE_EXE_ENUM：枚举规则 |
| 0x52 (82) | R | 无 | REGISTER_BINFMT：注册 exec load 处理 |
| 0x55 (85) | U | 无 | UNREGISTER_BINFMT：注销 |
| 0x4e (78) | N | `header {u32 type,u32 nips} + ips` / 或空 buf | PSAD_IP_LIST：type=4/10；`nips==0` 清对应 IP 列表；否则按类型计算长度，交给 `psad_set_ip_list`；`buf==NULL` 时清空 ipv4+ipv6 |

`filter_ioctl` 关键校验：
- 短路命令（0x71/0x6e/0x2a/0x2b/0x61/0x43/0x52/0x55，以及 0x4e 且 `buf==NULL`）在用户拷贝前直接执行；
- 固定长度：0x41/0x42/0x63 = 0x20；0x44/0x64 = 8；0x62 从用户前 2 字节读 `size` 且 `0x1c<size<=0x3fff`；0x4e 先 `copy_from_user` 8 字节头并校验 type∈{4,10}、`nips<=0xfffff`，type4 长度 `(nips+2)*4+0x18`，type10 长度 `(nips*4+2)*4+0x18`（具体以反汇编公式为准），`skip=0x18`；其他命令用 `strnlen_user(buf,0xffa)`，长度 `<4` 返回 `-EINVAL`；
- `access_ok`/`smith_copy_from_user` 拷贝后 `smith_kzalloc(len+1, GFP_KERNEL)`，最后 `filter_ioctl_internal` 用 `smith_kfree` 释放；失败返回 `-ENOMEM`/`-EINVAL`/`-EFAULT`。

`filter_store` 关键差异：
- 跳过前导空白后直接调用 `filter_ioctl_internal`；短路命令 0x71/0x6e/0x2a/0x2b/0x61/0x45/0x43/0x65/0x52/0x55 不要求数据长度；`IMAGE_MD5_ADD/DEL` 被禁止；
- 0x62 从 u16 size 校验 `len-i`；0x44/0x64 长度 8；其他命令 `strnlen` 限制在 `[4, 0xffa]`；分配 `len+1`、`memcpy`、调用 internal，成功返回长度。

### 5.5 模块参数（节选）

- 开关 param（`smith_hook.c`，默认 1）：`CONNECT_HOOK`、`BIND_HOOK`、`EXECVE_HOOK`、`CREATE_FILE_HOOK`、`PTRACE_HOOK`、`MODULE_LOAD_HOOK`、`UPDATE_CRED_HOOK`、`RENAME_HOOK`、`LINK_HOOK`、`SETSID_HOOK`、`PRCTL_HOOK`、`MEMFD_CREATE_HOOK`、`MOUNT_HOOK`、`DNS_HOOK`、`USERMODEHELPER_HOOK`、`UDEV_HOOK`、`CHMOD_HOOK`；
- 默认 0：`WRITE_HOOK`、`ACCEPT_HOOK`、`OPEN_HOOK`、`MPROTECT_HOOK`、`NANOSLEEP_HOOK`、`KILL_HOOK`、`RM_HOOK`、`EXIT_HOOK`；`CLOSE_HOOK` 在源码默认值中为 1；目标是否与源码完全一致应以参数区初始值为准。
- 其他：`dns_threshold`、`dns_intervals`；`psad_switch`、`psad_flags`（0600，带 get/set 回调）；`worker_stats`（0400）、`mem_stats`（0600）；`sid_<name>` 与 `smith_srcid`；`control_trace`（0600）。

## 6. 关键函数行为详解

### 6.1 `smith_is_trusted_agent@0xffffffffc02d0680`

修复 `0x2d06b9` 后完整行为：
1. `capable(0x10)`，即 `CAP_SYS_MODULE`；失败直接返回 0；
2. 取 `agents[0]`，为空返回 0；`r12 = current + 0x750`（task->comm）；
3. 循环遍历 `agents[]`（`driver`、`rst`、`elkeid-amd64`、`elkeid-arm64`）：逐个 `strcmp(current->comm, agents[i])`，命中返回 1；名单耗尽返回 0。

### 6.2 `filter_ioctl_internal@0xffffffffc02cc470`

入口先保存参数（`cmd` 在 edi，`data` 在 rsi，`len` 在 edx），默认 `rc=-EINVAL`，两阶段 switch：

**第一阶段（二进制对象/控制命令）**：
- `0x4e`：进入 PSAD 处理；对 `psad_ip_list` 校验 type/nips，分配/替换对应 ipv4/ipv6 列表，写锁或 `cmpxchg` 后 `call_rcu(psad_free_list_rcu)` 释放旧表；`nips==0` 走清空分支；
- `0x41` IMAGE_MD5_ADD：`write_lock(0x2d65f8)`，`kmalloc(0x38)` 节点，复制 size/hlen/id/hash（节点 +0x18..+0x30），按 size/hlen/hash 与现有节点比较插入 RB 树；重复返回 `-EALREADY`（-114）；
- `0x42` IMAGE_MD5_DEL：查找并删除；`0x45` 调 `image_md5_enum`；
- `0x44` IMAGE_EXE_DEL：按 8 字节 id 查 `exe_rule_list` 并删除；`0x65` 调 `rule_enum`；
- `0x62` IMAGE_EXE_ADD：校验 `size`、`nitems==4`、4 组 `off/len` 在数据范围内；`kmalloc(0x6c+3*next)` 分配 `rule_node`，复制 id/items，构造每项 KMP `next` 表，写锁后插入 hlist；重复 id `-EALREADY`；
- `0x63`/`0x64` 等无处理落默认 `-EINVAL`。

**中间处理**：对 `data` 做内联 `smith_strim`（去首尾空白，使用内核 ctype 表 `0xffffffff82087ea0`）并 `strnlen` 得到有效长度，随后进入第二阶段。

**第二阶段（字符串白名单与检查）**：
- `0x46` ADD_EXECVE_EXE_ALLOWLIST、`0x4a` ADD_EXECVE_ARGV_ALLOWLIST：分配 0x30 节点，保存字符串指针、长度、hash，写锁插入对应 RB 树（hash 重复/树满返回错误）；
- `0x59` DEL_EXECVE_EXE_ALLOWLIST、`0x6d` DEL_EXECVE_ARGV_ALLOWLIST：按 `hash_murmur_OAAT64` 查 RB 树删除并更新计数；
- `0x7a` EXECVE_EXE_CHECK：算 murmur hash，调用 `execve_exe_check(data,len,hash)`，并 `printk("[ELKEID DEBUG] execve_exe_check: %d %s\n")`；
- `0x7d` EXECVE_ARGV_CHECK：调用 `execve_argv_check(data,len)` 并打印 `[ELKEID DEBUG] execve_argv_check`；
- 其他命令返回 `-EINVAL`；最后 `smith_kfree(data)`。

### 6.3 `filter_ioctl@0xffffffffc02ce9d0` / `filter_store@0xffffffffc02ce800`

分别见 5.4 的协议/校验。反汇编验证：
- `filter_ioctl` 中 0x62 分支会在 user pointer 有效性检查前对 `current+0xafc` 做 pagefault 计数（`pagefault_disable/enable` 风格）并用内联 2 字节/8 字节拷贝读取 size/PSAD header；
- 用户数据 `skip` 字节头拷贝时 `filter_ioctl` 只把 `len-skip` 字节复制到内核缓冲区，`filter_ioctl_internal` 看到的 `len` 为总长度；
- `filter_store` 使用 `memcpy` 而不是用户拷贝，长度上限 0xffa。

### 6.4 `filter_exit@0xffffffffc02cdf50`

线性反汇编 235 条完整：清空 exe/argv allowlist RB 树并复位计数/限制，调用 `image_md5_clear`、`rule_clear`、`psad_ip4_clear`、`psad_ip6_clear`；若清理涉及 RCU 则尾部 `jmp rcu_barrier`（`0xffffffff81178fe0`，Ghidra 因尾部外部跳转标 bad instruction，不是坏字节）。

### 6.5 `rule_check@0xffffffffc02cbf00`

修 7 处后 117 条闭环指令：`read_lock` 保护规则 hlist；`ei`（exe_item 数组）非空时遍历所有 `rule_node`，要求 `nitems` 相等，逐项使用节点 item 的 KMP next 表匹配；命中将节点 id[8] 拷到输出并返回非 0；`ei` 为空时返回 `!hlist_empty`。

### 6.6 `anti_rootkit_worker@0xffffffffc02cb450`

工作线程每轮 `schedule_timeout_interruptible(0xdbba0)`（900000 jiffies，约 900 秒，HZ=1000 时），检查 `kthread_should_stop`，然后依次：
1. 打开 `/proc`，检查 `file->f_op` 与 `iterate`（`f_op+0x38`）：若 fops 自身不在 `core_kernel_text` 范围内（说明可能被篡改/隐藏），上报 `PROC_FILE_HOOK` 事件（xid=700/0x2bc）；
2. `analyze_syscalls`：遍历 `sys_call_table` 454 项（0x1c6）；对每个表项若地址不在 `core_kernel_text`，尝试 `get_module_from_addr`（全局 `0x2d65a0`），否则 `find_hidden_module(addr)`；上报 `SYSCALL_HOOK`（xid=701/0x2bd），payload 含 syscall 号与模块名/未知；
3. `analyze_modules`：取 `mod_kset`，加锁遍历 `module_kset` 链表，对每个 module 的 name 调用 `find_module`（全局 `0x2d65b8`）；若内核模块链表找不到，说明模块被隐藏，上报 `LKM_HIDDEN`（xid=702/0x2be），复制 name 到 payload；
4. `analyze_interrupts`：遍历 IDT 256 个 gate，解析 ISR 地址 `= (word@+6 << 16) | (dword@+8 << 32) | word@0`；若 ISR 非空且不在 `core_kernel_text`，同上解析模块，上报 `INTERRUPTS_HOOK`（xid=703/0x2bf），payload 含 id；
5. 事件经 `tb_lock_reserve(g_trace_ring, 0x58)` 写入 `tb_event_data`，填时间戳/事件头/模块名，`tb_unlock_commit`。锁：`mod_lock@0x2d65a8`。

`find_hidden_module@0xffffffffc02cb3c0`：遍历 `mod_kset` 的 kobject 列表（`kobj->name`、`kobj->mod`）；取 module name；用 `module_memory`（`mod+0x140` 的 MOD_TEXT base@+0x148）判断 `addr` 是否落在 `base..base+size`；命中返回 `mod->name`，否则 NULL；自旋锁 `kset+0x10` 保护。

`anti_rootkit_exit@0xffffffffc02cb390`：若 `g_worker@0x2d6598` 非空且非 `IS_ERR`，调用 `kthread_stop`（`0xffffffff81107af0`）；尾部外部跳转导致 Ghidra 标 bad，不是坏字节。

### 6.7 trace 控制面函数

见 5.1–5.3。补充二进制观测：
- `trace_get_control` trusted 分支实际复制的字段：`ti+0x70 = current+0x520`（pid）；`ti+0x20/+0x28 = current+0x750/+0x758`（comm 16B）；`ti+0x30..+0x68` 从 `current->nsproxy`（+0x7a8）→ uts_ns → utsname 的 nodename 区拷贝 8 个 qword；
- `trace_set_control` 对非空白首字符 `O` 的调试分支不执行白名单写操作，只打印当前打开计数和所有实例；
- `trace_ioctl_pipe` FORMAT 表位于 `0x2d4680`，共 `0x330/0x10 = 51` 项，每项 16 字节描述符；STAT 结构 0x70 字节。

## 7. 事件/Hook 清单与整体调用链

### 7.1 kprobe/kretprobe（来自目标符号与 smith_hook 源码对照）

- `call_usermodehelper_exec` → `call_usermodehelper_exec_pre_handler`（USERMODEHELPER 事件）；
- `security_sb_mount` → `mount_pre_handler`（MOUNT）；
- `security_inode_rename` → `rename_pre_handler` / `rename_and_link_handler`（RENAME）；
- `security_inode_link` → `link_pre_handler`（LINK）；
- `commit_creds`（kretprobe）→ `update_cred_pre_handler` / `smith_check_privilege_escalation` / `to_print_privilege_escalation`（UPDATE_CRED / 提权检测）；
- `security_inode_create` → `security_inode_create_pre_handler`（CREATE_FILE）；
- `security_file_mprotect` → `mprotect_pre_handler`（MPROTECT）；
- `__x64_sys_open` → `open_pre_handler`；`__x64_sys_openat` → `openat_pre_handler`（OPEN/OPENAT）；
- `vfs_write` → `write_pre_handler`（WRITE）；
- `__x64_sys_exit`/`__x64_sys_exit_group` → `exit_pre_handler`/`exit_group_pre_handler`（EXIT）；
- `security_path_rmdir`/`security_path_unlink`（kretprobe）→ `security_path_rmdir_pre_handler`/`security_path_unlink_pre_handler`（RM）；
- `__set_task_comm`（条件编译，目标是否注册以 init 为准，可在 `kprobe_hook_init` 中确认）。

### 7.2 tracepoint 与 syscall 分派

- 6 个固定 tracepoint：`sys_enter` → `smith_trace_sys_enter`；`sys_exit` → `smith_trace_sys_exit`；`task_rename` → `smith_trace_task_rename`；`sched_process_exit` → `smith_trace_proc_exit`；`sched_process_exec` → `smith_trace_proc_exec`；`sched_process_fork` → `smith_trace_proc_fork`。
- syscall 事件由 `smith_trace_sys_enter/sys_exit` 统一分派到具体处理器：`accept`/`bind`/`connect`/`close`/`execve`/`fchmod`/`fchmodat`/`chmod`/`finit_module`/`init_module`/`kill`/`tgkill`/`tkill`/`memfd_create`/`nanosleep`/`prctl`/`ptrace`/`recvmsg`/`recvdat`/`ptrace` 等（目标符号见 `symbols.json`）；另有 `tcp_finish_connect_handler`、`inet_release_handler`、`connect4/6_lru_cache_insert` 跟踪连接。

### 7.3 其他来源

- 网络：PSAD netfilter hooks `smith_nf_psad_v4_handler`/`smith_nf_psad_v6_handler`（注册/注销 `smith_nf_psad_reg`/`smith_nf_psad_unreg`），DNS 解析处理 `smith_process_dns.isra.0`，DNS 统计阈值参数 `dns_threshold`/`dns_intervals`；
- USB/udev：`smith_usb_ncb`（USB notifier，触发 UDEV 类事件）；
- anti-rootkit：每 900 秒 worker 生成 700–703 四类内部事件；
- 事件统一进入 `g_trace_ring`，由 `trace_read_pipe` 消费；用户态通过 `control_trace` sysfs 获取可信进程 fd 后 read/ioctl。

## 8. 安全性、用途与风险点

- **用途**：主机入侵检测/EDR，覆盖进程执行、文件创建/删除/重命名/链接/写入/权限变更、网络连接与 DNS、模块加载、凭证提升、ptrace、内存保护、用户态助手调用、USB 设备等；白名单/哈希/规则用于降低误报与阻断策略；anti-rootkit 用于发现内核态隐藏模块、syscall 表 hook、IDT hook、/proc fops 篡改。
- **权限模型**：`control_trace` 参数权限 0600，但真正的访问控制由 `smith_is_trusted_agent` 完成：`capable(CAP_SYS_MODULE)` + `comm` 白名单。`comm` 可由用户态 `prctl`/`exec` 修改，因此具有 `CAP_SYS_MODULE` 权限的进程可冒充 `driver`/`rst` 获取 `trace_pipe` fd；这本质上是“高权限进程间信任”而非强安全边界。
- **接口攻击面**：`trace_ioctl_pipe` 的 FILTER 子命令接受用户指针，`filter_ioctl` 做了 `access_ok`/长度/边界校验并拷贝到内核缓冲；`filter_ioctl_internal` 的 RB 树/规则链表操作有锁，但大量分支依赖调用方保证 `len` 与结构一致性。修复后确认的边界：`exe_rule` 校验 `0x1c<size<=0x3fff`、4 项 off/len 边界、`psad nips<=0xfffff`、字符串 length `[4,0xffa]`。
- **DoS/逻辑风险**：`filter_store`/`filter_ioctl` 中白名单/规则数量上限和 RB 树深度、`image_hash` 的 128-bit hash 比较逻辑决定资源消耗；`trace_read_pipe` 每次最多读取若干事件且要求至少 32 字节余量，避免用户缓冲溢出；`anti_rootkit_worker` 遍历 454 项 syscall 表与 256 项 IDT 时持有 `mod_lock`，在高并发模块加载场景可能引入锁竞争/延迟。
- **检测局限**：anti-rootkit 主要检查 text 段地址是否落在 `core_kernel_text`/已加载 module text；对 inline hook、数据段函数指针、ftrace、eBPF、隐藏进程/文件、仅修改页表或未移除链表节点的 rootkit 覆盖有限；`find_hidden_module` 依赖 module_kset 和 module_memory，遇到刻意伪造 `mod->name`/`find_module` 返回值仍可能绕过。
- **完整性**：本次只修复可验证的 663 个字节，未修复区域仍存在坏字节，因此本报告不将未验证 hook 细节作为确定结论。

## 9. 发现/修复/未恢复清单与不确定性

### 9.1 已修复并通过反汇编验证的重点函数

`filter_ioctl_internal`、`filter_ioctl`、`filter_store`、`filter_exit`、`execve_exe_check`、`execve_argv_check`、`rule_check`、`rule_enum.constprop.0`、`image_md5_check`、`image_md5_enum`、`print_execve_allowlist`、`print_argv_allowlist`、`smith_is_trusted_agent`、`trace_read_pipe`、`trace_get_control`、`trace_set_control`、`trace_ioctl_pipe`、`trace_release_pipe`、`trace_is_empty`、`anti_rootkit_worker`、`find_hidden_module`、`anti_rootkit_exit`、`psad_ip4_check`、`psad_ip4_clear`、`psad_ip6_check`、`psad_ip6_clear`、`image_md5_clear`、`del_all_execve_exe_allowlist`、`del_all_execve_argv_allowlist`、`kprobes_exit`、`hlist_enum`、`hash_murmur_OAAT64`。

完整补丁（VA、文件偏移、原字节、新字节、原因、置信度）见 `patch_list.json` / `patch_list.csv`。

### 9.2 Ghidra 仍报 bad instruction 但并非坏字节的情况

- `trace_get_control`、`filter_exit`、`anti_rootkit_exit`：尾部伪代码被外部 tail-jump（`scnprintf`/`rcu_barrier`/`kthread_stop`）截断；线性反汇编已验证完整闭合；
- `image_md5_enum`、`print_argv_allowlist`、`print_execve_allowlist`、`rule_enum.constprop.0`：函数尾部调用外部打印/锁函数或溢出路径含 `ud2`，Ghidra 标 `halt_baddata`/`invalidInstruction`；线性反汇编正常；
- `trace_ioctl_pipe`：Ghidra 因 `__stack_chk_fail`/下一函数边界误判导致尾部污染；主体逻辑以线性反汇编为准。

### 9.3 尚未系统修复的函数（限制）

- ring buffer 内部：`tb_wake_up_waiters`、`tb_get_reader_page`、`tb_wake_waiters_cpu`、`tb_advance_reader`、`tb_buffer_peek`、`tb_move_tail`、`__tb_reserve_next.constprop.0`、`tb_update_pages_handler`、`tb_empty_cpu`、`tb_commit` 等仍有坏点；
- 早期/辅助处理：`drvstats_get_params`、`psad_get_params`、`drvstats_set_params`、`smith_get_hash_file`、`get_process_socket.constprop.0`、`kprobe_hook_exit` 等仍有坏点；
- 规则/白名单辅助：`clear_rb_hash`、`rbtree_clear.part.0`、`tt_rb_clear_node`、`tt_rb_*`、`hlist_*`、`memcache_*` 等；
- 大量 hook print handler（`tcpconn4/6_print`、`accept_print`、`file_creation_print`、`do_init_module_print`、`mprotect_print`、`execve_print` 等）和 sysret handler 内部仍有密集坏点。

启发式扫描（按可疑助记符 + 入口字节）显示 282 个符号中约有 169 个函数仍包含未人工确认的可疑指令/入口形态；其中很多是合法的 `add/sbb/sar` 等计数/算术指令，属于误报，但也确实包含上述未修函数。对这部分函数的语义判断以公开源码对照为主，未达到与 32 个重点函数同等的字节级确定性。

### 9.4 数据/符号不确定性

- 目标内嵌版本字面量是 `LKM_VERSION` 而非 `1.9.1.9`；不能据此判断实际发布版本号；
- 两个函数地址重叠（`0x2b7c00`、`0x2bbc00`）提示 `st_value` 可能仍有未修复项或符号别名，涉及这两个函数（`smith_trace_proc_exec`/`smith_fget_raw`，`rmdir_pre_handler`/`unlink_pre_handler`）的边界与入口结论需谨慎；
- `g_control_trace` 当前数据内容为 `LKM_VERSION`，与 sysfs 默认读取一致；若实际运行参数写入会改变内容；
- 本报告中的“有效补丁 663”是 `patch_list.json` 中非 no-op 条目数；no-op 条目为清理前的占位记录，不改变镜像。

## 10. 产物文件与复现命令

### 10.1 产物（目标目录 `target_dump/analysis/elkeid/`）

- `REPORT.md`：本报告；
- `artifacts/elkeid_text_patched.bin`：修复后的 .text 副本（131072 字节）；
- `artifacts/elkeid_synth_fixed.elf`：修复后的合成 ELF（4 个 PT_LOAD + symtab/strtab/shstrtab，0x39280 字节，entry `0xffffffffc02b1000`，可直接交给 rizin/rz-ghidra）；
- `artifacts/patch_list.json`、`artifacts/patch_list.csv`：663 条有效补丁，字段含 VA/文件偏移/原字节/新字节/原因/置信度；
- `artifacts/symbols.json`：修复后的 282 个符号（含 `st_name`/`st_value` 修复）；
- `scripts/rebuild.py`：由原始段 + `artifacts/patch_list.json` + `artifacts/symbols.json` 重建文本/补丁/ELF；
- `scripts/decompile_key_funcs.py`：批量调用 rizin + rz-ghidra 生成关键函数 .c；
- `decompiled/`：32 个关键函数反编译 `.c` 与 `manifest.json`。

### 10.2 复现命令（工作目录 `/home/zzx/projects/kata-kernel-dump`）

```bash
# 1) 重建修复文本、补丁清单、合成 ELF
python3 target_dump/analysis/elkeid/scripts/rebuild.py
# 输出：effective patches 663 skipped noop 0 elf size 0x39280

# 2) 重新反编译关键函数（需安装 rizin 0.9.1 + rz-ghidra）
python3 target_dump/analysis/elkeid/scripts/decompile_key_funcs.py

# 3) 单函数反汇编检查（raw 文本段）
rizin -q -e scr.color=0 -a x86 -b 64 -m 0xffffffffc02b1000 \
  -c 'e asm.bytes=true; s 0xffffffffc02cc470; pd 40' \
  target_dump/analysis/elkeid/artifacts/elkeid_text_patched.bin

# 4) 合成 ELF 检查
readelf -h -S -l target_dump/analysis/elkeid/artifacts/elkeid_synth_fixed.elf
```

### 10.3 关键校验数据

- `elkeid_text_patched.bin` sha256：`95e989d4d9161f160c272ac0d028822e1cac78056df93f886a8b620a0eb5976a`；
- `elkeid_synth_fixed.elf` sha256：`09d7effbc40f766e3e0828a7b3a8d7b0ffd46f9b33b519b35a0522a30cb8016c`；
- `patch_list.json` sha256：`e86eb970248c94c7d10eca58e8f8adcfcb9b808ed049898f2f03fef8439ae131`；
- `symbols.json` sha256：`045bb11779cb5dbcd16675d67742e8c3b698ce414033d0c91c9957fc2a91dbac`。

## 11. 关键字符串/证据索引（节选）

- `control_trace`：`0xffffffffc02e5035`；`trace_pipe`：`0xffffffffc02e5070`；`KMOD: LKM_VERSION PIPE: %d\n`：`0xffffffffc02e507b`；`%s\n`：`0xffffffffc02e5097`；`trace proc_entry opened %d times:`：`0xffffffffc02e5738`；`%6d: %u %16s %s\n`：`0xffffffffc02e5043`；`inconsistent values: %d %d\n`：`0xffffffffc02e5054`；
- `g_control_trace`/`LKM_VERSION` 数据：`0xffffffffc02d22a0`；`agents` 名单：`0xffffffffc02d5140`；
- filter 调试/打印：`[ELKEID DEBUG] execve_exe_check: %d %s\n` @`0xffffffffc02e6528`，`[ELKEID DEBUG] execve_argv_check: %d %s\n` @`0xffffffffc02e6550`，`allowed ipv4 addrs to bypass psad:` @`0xffffffffc02e64a8`，`allowed ipv6 addrs to bypass psad:` @`0xffffffffc02e64d0`，`enuming exe/cmd rules: %px\n` @`0xffffffffc02e5690`，`(null)` @`0xffffffffc02e5689`，`%4d: %8.8s %d %s|%s|%s|%s\n` @`0xffffffffc02e56ac`；
- anti-rootkit：`/proc` @`0xffffffffc02e5648`，`open /proc error` 等日志 @`0xffffffffc02e564e`/`0xffffffffc02e566b`；
- 路径字符串 `/elkeid/elkeid-driver/src/trace_buffer.c` @`0xffffffffc02e5760`；
- 控制/参数名（rodata/data）：`mem_stats`、`worker_stats`、`psad_flags`、`psad_switch`、`dns_intervals`、`dns_threshold`、`control_trace`、`sid_*` 等。

## 12. 结语

本模块是典型的“事件采集 + 用户态消费 + 策略过滤 + rootkit 检测”内核 EDR。关键接口和核心函数已在字节级修复后完成分析，修复清单可审计回放；未修复的通用 hook/ring buffer 内部函数在报告中明确标注为限制，不应据本报告对其细节作确定性推断。
