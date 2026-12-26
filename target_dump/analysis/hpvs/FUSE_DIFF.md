# hpvs 内嵌 fuse 与主线 6.6.95 的函数级差异

参照源：`gregkh/linux` tag `v6.6.95` 的 `fs/fuse/*.c` 十个文件，提取 361 个 `fuse*` 函数名。
对照：`hpvs_030507` 模块内 236 个 `fuse*` 符号（已归一 `.isra/.constprop/.cold/.part` 后缀）。

| 项 | 数量 |
|---|---|
| 模块内 fuse 函数 | 236 |
| 主线 fuse 函数 | 361 |
| 仅模块有（厂商分支） | 59 |
| 仅主线有（被删/被内联/被替换） | 184 |

## 1. 最关键的替换：整个请求拷贝机制被换掉

主线 `fuse_copy_*` 八个函数（`copy_args` / `copy_do` / `copy_fill` / `copy_finish` / `copy_init` /
`copy_one` / `copy_page` / `copy_pages`）在模块内**一个都不存在**，取而代之的是
`fuse_send_req` / `fuse_send_req_with_token` 家族。这意味着主线那套 iovec→page 的逐段拷贝与
长度收敛逻辑整体被厂商自研路径替换——**这是最该做函数级对照的区域**（也是 FUSE 历史上出漏洞最多的地方）。

## 2. 五套厂商私有机制（59 个新增函数的分组）

| 分组 | 数量 | 代表函数 |
|---|---|---|
| backend / token | 12 | `fuse_backend_init`、`fuse_backend_get_token`、`fuse_backend_put_token`、`fuse_send_req_with_token`、`fuse_bg_token_init` |
| gvs（stage2 / upgrade / degrade） | 5 | `fuse_gvs_init`、`fuse_gvs_stage2`、`fuse_gvs_upgrade`、`fuse_gvs_degrade` |
| chan | 5 | `fuse_chan_new`、`fuse_chan_init`、`fuse_attach_chan`、`fuse_chan_delete` |
| conn | 4 | `fuse_alloc_conn`、`fuse_conn_new`、`fuse_conn_delete`、`fuse_conn_invalidate_inode_write` |
| metrics | 4 | `fuse_record_kernel_metrics`、`fuse_send_metrics`、`fuse_init_kernel_metrics` |
| phase | 2 | `fuse_req_phase_change`、`fuse_req_phase_record` |
| writeback | 4 | `fuse_inode_writeback`、`fuse_range_has_writeback`、`fuse_range_needs_writeback` |
| 其他 | 23 | `fuse_get_access`、`fuse_enable_dma_premap_read`、`fuse_lock_owner_id_fast`、`fuse_degrade`、`fuse_upgrade` |

`fuse_degrade` / `fuse_upgrade` / `fuse_gvs_*` 这一组说明存在**运行期降级/升级状态机**，
`fuse_backend_*` + token 说明存在**后端配额/令牌**模型——两者都是主线没有的语义，也是权限判断可能绕过的地方。

## 3. 差异性质提示

- 184 个"仅主线有"里含大量 `fuse_ctl_*`、`fuse_dev_do_read/write`、`fuse_copy_*`，
  说明厂商分支**删掉了控制面（/dev/fuse control）与旧拷贝路径**，攻击面反而变窄，但替换路径未经主线审计。
- `fuse_do_ioctl` 在模块内 3333 字节，与主线同构；ioctl 侧未见长度类缺陷（见 `IOCTL_AUDIT.md`）。

## 4. send_req 替换路径的下钻结论（2026-12-26）

`fuse_send_req`（13B）与 `fuse_send_req_with_token`（16B）都只是 thunk：
`xor/mov %edx,0|1` → `jmp __fuse_send_req`。真实实现是 `__fuse_send_req`（322B，offset +0x11580）。

`__fuse_send_req` 的行为：

```
edi = *(u16*)(req->args + 0xc)          ; nargs（u16）
eax = fuse_len_args(args + 0x18, nargs) ; 32 位累加，16 字节步长
eax += 0x28 + (u8)req->0x5f             ; 头部 + 标志位
req->0x38 = eax                          ; 存入长度字段
... 遍历 fc->ops（fc+0x18）：
    *(+0x50)  ← send            (2 参数)
    *(+0x38)  ← alloc           (2 参数)
    *(+0x40)  ← 另一路 send     (3 参数，结果存 req+0xd0)
    *(+0x30)  ← flush/interrupt (3 参数)
```

**重要更正**：`fuse_len_args`（+0x17e50）与主线 `fs/fuse/dev.c:183` 的 `fuse_len_args`
逐字节同构（16 字节步长 + 32 位累加），**不是厂商改动**；主线同样不做溢出检查，
安全性依赖 `nargs` 为 u16 且总长在传输层被实际 iov 长度约束。所以这条路径不是差异点。

真正的替换发生在**传输层 ops 表**（`fc+0x18`），厂商用自有实现填了 alloc/send 槽位。
对应实现落在下列私有符号族（按大小排序，即攻击面排序）：

| 符号 | 大小 | 作用推断 |
|---|---|---|
| `fsvq_enqueue_req` | 4563 | 请求入队（描述符构造 / 提交给后端），最大单体 |
| `vringh_getdesc_iotlb` | 1517 | 取描述符链（带厂商 IOTLB 变体） |
| `fsvq_dispatch_work` | 1337 | 工作队列分发 |
| `fsvq_done_notify_and_request` | 909 | 完成通知 |
| `fsvq_abort` | 890 | 中止路径 |
| `vringh_iov_push_iotlb` | 251 | 把数据推进 iov（数据面搬移点） |

`vringh_*_iotlb` 这 13 个符号是主线 `drivers/vhost/vringh.c` 的厂商副本（带 IOTLB 翻译），
主线那份是 guest→host 数据面历史漏洞高发区，副本未经主线后续修复 → 是下一个该审的目标。

注：`.data/.rodata` 的指针表扫描未命中（两个 dump 都是 114688 字节，疑为同一段/质量不足），
故 ops 表内容改用符号族反推，未逐个槽位核对。

## 5. 数据面 IOTLB 路径审计（vringh_*_iotlb + iotlb_translate）

结构：`vringh_getdesc_iotlb`（1517B）是主线 `vringh_getdesc_kern` + `__vringh_iov` + `copydesc_kern` 的合并变体，
描述符不再直接解引用 guest 内存，而是经 `copy_from_iotlb` → `iotlb_translate` → bvec 翻译。

### 校验项（逐条核对二进制）

| 校验 | 证据 |
|---|---|
| 空环 / 已消费完 | `movzwl (%rax),%eax; cmp %ax,0x4(%r13)` → 走返回 0 |
| head 越界 | `movzwl (%rax),%esi; cmp %edx,%esi; jae` → `vringh_bad` |
| 描述符拷贝短读 | `copy_from_iotlb` 后 `cmp $0x10,%eax`，不为 16 即错 |
| 链长 / next 越界 | `cmp %edi,0x10(%r13); jb err` + `cmp %r15d,%r14d; jg err` |
| 缺失映射 | `vhost_iotlb_itree_first` == NULL → -EINVAL |
| iova 早于映射起点 | `mov 0x28(%rax),%rdx; cmp %rdx,%r14; jb err` |
| 权限 | `and 0x48(%rax),%edi; je err`（RO=1，WO=2） |
| 跨多个映射 | 循环填 bvec，单段长度 `min(映射剩余, 请求剩余)`，最多 16 项，超限 -EINVAL |
| 单次拷贝长度 | `cmp $0x7fffffff,%rbx; ja ud2` |

共 9 处 `vringh_bad`，与主线 `__vringh_get_head`/`__vringh_iov` 的报错点数量一致，
边界检查骨架完整保留，翻译层额外做了"分段钳制 + 段数上限 + 权限掩码"。

### 发现的小问题（非安全）

`copy_from_iotlb` / `copy_to_iotlb` 调用 `iov_iter_bvec()` 时方向参数写反：
from 传 1（ITER_DEST）、to 传 0（ITER_SOURCE），与实际数据流相反。
该参数在 6.6 仅作断言/优化提示，不影响正确性，但说明这段代码欠缺主线那样的审阅。

### 待续

`fsvq_enqueue_req`（4563B）内的 `sg_init_fuse_args.isra.0` / `virtio_fs_handle_data_sg`
是载荷真正入队的地方，sg 表长度与 `fuse_len_args` 结果、`MAX_SG`/`out_sgs` 上限的关系尚未核对。

## 6. sg 载荷路径审计（fsvq_enqueue_req 的 sg 分配与填充）

### 计数与分配（off +0x100 ~ +0x15x）

```
; 计数：对每个 page 参数按 descs[i].length 与剩余长度取 min 累加
25fe42: edx = args[last].size              ; 待覆盖字节数
25fe51: eax = descs[i].length; min(edx,eax); edx -= ……直到 edx==0 或 i==num_pages
25fe69: ebp += 已用页数
25fe6b: r13d = ebp + 1
25fe6f: cmp $0x6,%r13d ; jbe 栈上 6 项路径
25fe7b: kmalloc(ebp * 8)     → sgs 指针数组   ← 注意是 ebp，不是 ebp+1
25fe8c: kmalloc(r13d * 0x20) → sg 数组 = (ebp+1)*32
```

### 填充与一致性校验（off +0x146）

```
260146: rsi = sg 数组;  rdx = sgs 数组;  rcx = count*32
26015c: *rdx = rax (sgs[i] = &sg[i]); rax += 0x20; rdx += 8 ……循环 count 次
260138: cmp %ebp,%r8d ; jne 0x260ab1        ; count（out+in 实际填充数）必须等于 ebp
260ab1: ___ratelimit → ud2 → -EINVAL         ; 不一致直接失败
```

结论：`sgs` 按 `ebp` 项分配、填充也是 `ebp` 项，`sg` 多给 1 项作哨兵，
并有**硬性**一致性校验（主线这里是 `WARN_ON` 只警告）。分配长度两者不对称但没有越界窗口。

### `virtio_fs_handle_data_sg`（553B，厂商新增）

对一段 page-sg 做 `hpvs_dma_map_sg_attrs` 映射：
- 映射前把区间末端 sg 项（`sg + (start+num)*32`）保存到栈并清零（哨兵）
- 映射后恢复；`eax > 1`（映射返回多段）时用 `*count_ptr += mapped` 修正总计数
- `*count_ptr < start` 时走单独的重排路径（0x25dc75）
- 返回负数（映射失败）走错误路径，不改计数

未见长度/索引越界；映射结果与 sg 表索引通过 `count_ptr` 单一来源维护。

### 本阶段结论

sg 载荷路径**未发现内存破坏类缺陷**。整个 hpvs 审计四个方向（ioctl 入口、长度算术、
IOTLB 数据面、sg 入队）全部是负结果，仅有两处非安全瑕疵：
1. `iov_iter_bvec` 方向参数写反（§5）
2. `sgs`/`sg` 分配长度不对称（(n)/(n+1)），靠一致性校验兜底
