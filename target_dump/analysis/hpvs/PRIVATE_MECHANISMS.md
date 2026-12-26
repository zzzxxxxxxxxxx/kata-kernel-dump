# hpvs 私有机制（backend/token、gvs 升降级）与控制面（hpvs_proxy）

## 1. backend token：配额门

`fuse_backend_get_token(conn, req)`（673B）：

```
if (req->flags & 0x4)              ; 后台请求走 per-cpu 桶（conn+0x1000）
   bucket = percpu + 0x1000
limit = conn+0xc2c ；cur = conn+0xc40
if (cur != limit) { lock cmpxchg(cur, cur+1) 循环 }   ; 非阻塞快路径
else → 加锁：cur >= limit ? 置 blocked=1(conn+0xc44)、把 req 挂到 conn+0x10 链表、
        conn+0xc3c++ → 返回 1/2
解锁后 up_read()，blocked 为真则 wait_event(conn+0xc10, !blocked)
   - 被信号打断 → -EINTR 写 req->out.h.error、fuse_request_end()、返回 3
释放时：cur-- ，若 cur < limit 且之前 blocked → __wake_up(conn+0xc10)
```

结论：计数器用 `lock cmpxchg`/`lock xadd`，阻塞标记与唤醒成对，EINTR 路径正确回收请求；
`cur/limit` 都是 32 位且与 clamp `0x7fffffff`（避免减法下溢）配合。**未发现配额绕过或下溢**。

## 2. gvs / 降级链

`| backend gvs degrade upgrade stage` 相关函数共 57 个，呈四层同构：

| 层 | 代表 |
|---|---|
| iova | `iova_zone_degrade_030124`、`iova_cache_upgrade/degrade/stage2` |
| pfs | `pfs_gvs_init`、`pfs_upgrade_stage`、`pfs_degrade`、`pgvs_degrade_to_030128` |
| fuse | `fuse_gvs_init`(2133B)、`fuse_upgrade`(3187B)、`fuse_degrade`(774B) |
| vduse | `vduse_stage2`、`vduse_upgrade`、`vduse_degrade` |

函数名里的 `030124 / 030128 / 030132 / 030151` 是**版本/日期戳**，说明降级点是按版本区间维护的兼容开关：
每个部件都能在运行期"stage2（分阶段）/upgrade/degrade"之间切换。

`vs_get_gvs_pflag(idx, sub)`（55B）的边界检查完整：
`cmp idx,count; jae → NULL`、`lea idx*24`、`cmp sub, +0x10; jb → NULL` → 返回 `base + sub*4`。

`fuse_gvs_upgrade`(178B) 只做 `vs_get_gvs_pflag` → `fuse_req_layouts_init` → 打日志，
真正的重活在同名层的 `fuse_upgrade`(3187B)：4 次 `__alloc_percpu` + 4 次 `free_percpu`（per-cpu 状态重建），
12 处 ratelimit/printk（每步都有日志埋点）。

## 3. hpvs_proxy 控制面

284 个函数，两类：

**(a) 钩子包装（约 240 个，每个 150~250B，模板完全一致）**

```
vs_XXX(a, ...):
    id = obj->68->{0xc0|0xc4|0xfc|0x104}       ; 所属 vq/zone 的编号
    vsm_begin_access(id, &cookie)               ; 0x2127c0 进入访问
    ops = obj->68->0xa0
    fn  = ops->{0x20|0x30|0x38|0x40}
    if (fn) fn(...)                             ; ← 空指针路径逐函数不同（多数返回 -ENOSYS，void 回调直接跳过）
    vsm_end_access(id, cookie)                  ; 0x212a00 退出访问
```

覆盖 VFS inode/file/dentry/super、address_space、vm_operations、virtio config 与 dma-mapping 全套。
意义：**每次操作都被"访问计数"包住**，这正是 `vsp_*` 升降级/冻结/卸载状态机赖以判断"现在能不能替换模块"的依据。
注意：不能把 203 个包装函数笼统说成"空 ops 返回 0/放行"；已核对 `vs_i_permission` 空 ops 返回 -ENOSYS，需按函数逐个分类（见 §7）。

**(b) vsp 状态机（约 40 个）**

`vsp_send/recv/none/fail` 四通道各有 `count_inc/dec/dec_and_test`、`end_wq_wait/wake_up_all`、
`stop_send/stop_recv_inc`；配合 `vsp_is_upgrading_get/set`、`vsp_is_unloading`、`vsp_set_no_unload`、
`set_upgrade_timeout_s` / `set_freeze_timeout_s`（sysfs 可调）、`upgrade_is_broken`、`trigger_upgrade/freeze/unload`。

## 4. 本次能确认 / 不能确认

能确认：token 配额、gvs pflag 边界、钩子模板的 begin/end 成对语义。

**不再需要补 dump，也不需要目标机 root**：`hpvs_proxy` 全部 284 个符号的偏移都能用模块自身的
`core_kallsyms`（即 `target_dump/modules/module_symbols.map`）离线确定；之前以为"出界"的权限钩子都在
已 dump 的有效区内（见 §5 更正）。`vs_i_permission`(0x6860) 空 ops 路径设 `ebp=0xffffffda`，
返回 `-ENOSYS`（拒绝），不是放行；`vs_i_set_acl`/`vs_vm_fault` 同样返回 -ENOSYS，
`vs_kt_namespace` 在入口预置默认返回值 -ENOSYS。

剩余待做：按各函数返回值寄存器把 203 个包装函数的空 fn 语义逐个分类（除显式跳到 -ENOSYS 的外，
其余是直接跳到尾声的路径，可能是 void 回调或在入口预置了默认返回值，需要逐个确认）。

## 5. 更正：`module_symbols.map` 的 hpvs_proxy 偏移是真实地址（旧"合成假地址"结论作废）

旧结论（上一版本节）作废。根因是算偏移时用了错误的 TEXT 基址：
`hpvs_proxy` 真实运行时 TEXT 基址是 `0xffff87ffc0219000`（canonical `0xffffffffc0219000`），
而旧文用了 `0xffff87ffc0211000`（那是 `virtio_fmmap` 的 DATA 基址），把所有偏移都多算了 `0x8000`。
换算后：`vs_kt_get_ownership 0xbdb0→0x3db0`、`vs_kt_namespace 0xbe50→0x3e50`、
`vs_dma_map_page 0xb610→0x3610`、`vs_i_set_acl 0xd990→0x5990`、`vs_i_permission 0xe860→0x6860`、
`vs_vm_fault 0x12970→0xa970`。

离线核对（`scripts/map_proxy_hooks.py`，结果 `artifacts/hpvs_proxy_hooks.tsv`）：

- `module_symbols.map` 中 hpvs_proxy 共 284 条，偏移范围 `0x0 ~ 0xafe0`（最大为 `proxy_exit`/`cleanup_module` 同址），
  全部落在有效 dump 区（`0x0 ~ 0xb09c`）内，没有一条 ≥ `0xb0a0`。
- 284/284 个地址处都是合法函数入口（入口 `0f1f44000090` / `55` / `e8` / `f3 0f 1e fa`）；
  去除同址别名后 283 个函数恰好满足 `next = align16(prev + size)`，这是模块链接器的正常顺序布局，
  不能据此推断为"顺序拼装"。
- `0xffffffffc0220000` 对应偏移 `0x7000`，现有 `hpvs_proxy.text.bin` 在该处是有效代码；
  之前 CR2 未映射的观测与当前这份 dump 不自洽（属另一次 boot / 地址算错），不能用来否定符号表。

因此：数据本来就没有"放错位置"，不需要拼数据，也不需要再上目标机。直接用
`offset = 符号地址 - 0xffff87ffc0219000`（canonical 减 `0xffffffffc0219000`）即可。

## 6. `hpvs_proxy` 模板函数的分布（已 dump 部分，离线统计）

- 203 个模板函数入口全部位于 `0x1ab0 ~ 0xaf00`，均有真实符号名（全部 `vs_*`）。
- `vsm_begin_access`(0x17c0) 与 `vsm_end_access`(0x1a00) 成对出现 203 次，无遗漏、无单边调用。
- 派发槽分布（按 `mov 0x??(%rXX),%rYY` 立即数统计）：`0x30` 最常见（129），其次 `0x20`、`0x38`、`0x40`、`0x48`、`0x50`；对象 id 常见取自 `0x100` / `0x68` 二级偏移。
- 该分布说明钩子覆盖 VFS 的多个 vtable（inode/file/dentry/address_space/vm_ops）；现在已通过 `module_symbols.map` 完成命名（见 §7）。

## 7. 模板函数结构统计（离线，来自现有 45KB dump）

- 203 个模板包装函数的符号名/偏移/尺寸/两处 `vsm_*_access` 调用位置全部离线确定：
  `artifacts/hpvs_proxy_hooks.tsv`（203 行，由 `scripts/map_proxy_hooks.py` 生成）。
- 203 个函数均为真实符号，全部以 `vs_` 命名；`module_symbols.map` 的 284 个符号里除这 203 个外，
  其余 81 个是 `vsp_*`/`vsm_*`/工具函数/模块 exit 等（不在模板集合内）。
- 旧版 §7 的「20/203 空 fn 直接返回 0」及其偏移清单作废：那些偏移落在函数序言中间而非入口/返回点
  （例如 0x6874 是 `vs_i_permission` 序言里的 `push rbp`，其空 ops 实际返回 `-ENOSYS`）。
- 空 fn 语义需要按每个函数的返回值寄存器重新分类；目前只确认 `vs_i_permission`/`vs_i_set_acl`/
  `vs_vm_fault`/`vs_kt_namespace` 返回 `-ENOSYS`，勿再概括为"返回 0=成功"。
