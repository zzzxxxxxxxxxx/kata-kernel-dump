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
    if (fn) fn(...)                             ; ← 为空则直接跳过，返回 0（视为成功）
    vsm_end_access(id, cookie)                  ; 0x212a00 退出访问
```

覆盖 VFS inode/file/dentry/super、address_space、vm_operations、virtio config 与 dma-mapping 全套。
意义：**每次操作都被"访问计数"包住**，这正是 `vsp_*` 升降级/冻结/卸载状态机赖以判断"现在能不能替换模块"的依据。

**(b) vsp 状态机（约 40 个）**

`vsp_send/recv/none/fail` 四通道各有 `count_inc/dec/dec_and_test`、`end_wq_wait/wake_up_all`、
`stop_send/stop_recv_inc`；配合 `vsp_is_upgrading_get/set`、`vsp_is_unloading`、`vsp_set_no_unload`、
`set_upgrade_timeout_s` / `set_freeze_timeout_s`（sysfs 可调）、`upgrade_is_broken`、`trigger_upgrade/freeze/unload`。

## 4. 本次能确认 / 不能确认

能确认：token 配额、gvs pflag 边界、钩子模板的 begin/end 成对与空 ops 静默放行语义。

不能确认（重要）：`vs_i_permission`(0xe860)、`vs_i_set_acl`(0xd990)、`vs_kt_get_ownership`(0xbdb0)、
`vs_kt_namespace`(0xbe50)、`vs_vm_fault`(0x12970) **都超出当前 hpvs_proxy dump 有效区**：
`hpvs_proxy.text.bin` 只有 49152 字节，有效数据止于 `0xb09c`（109/284 函数），其后被清零。
要判断"权限钩子在空 ops 时是否 = 放行"，必须补 dump `0xb000~0x13000` 这一段。

## 5. 更正：`module_symbols.map` 里 hpvs_proxy 的偏移是合成的假地址

证据链（2026-12-26）：

1. 按 `base+0xb000` 走模块加载通道补 dump，返回整页 `0x41` 填充（即整页读失败后的填充图案），`0xb000~0xd000` 区间 25 个符号序言合法率 **0/25**。
2. 改用 nft 读原语直读 `0xffffffffc0220000`（= base+0xb000）：内核 `CR2: ffffffffc0220000` → **该页未映射**。
3. 现有 `hpvs_proxy.text.bin` 有效数据止于 `0xb0a0`，即 `.text` 就 45KB，`0xb000` 之后没有可执行映射。
4. 在 45KB 内统计 `call vsm_begin_access` / `call vsm_end_access`：各 **203 处**，模板包装函数实际分布在 `0x1ab8 ~ 0xaf0c`。

结论：`hpvs_030507/hpvs_proxy` 的 `module_symbols.map` 中偏移 ≥ `0xb0a0` 的条目（含 `vs_kt_get_ownership 0xbdb0`、`vs_kt_namespace 0xbe50`、`vs_i_set_acl 0xd990`、`vs_i_permission 0xe860`、`vs_vm_fault 0x12970`、`vs_dma_map_page 0xb610`）**全部作废**，它们是合成 ELF 顺序拼装出来的，不对应真实地址。

因此：**不需要补 dump**。203 个模板钩子（含上述 5 个）都已在现有 `hpvs_proxy.text.bin` 里，缺的只是「名字 → 真实偏移」的对应关系。这个只能从 root 下的 `/proc/kallsyms`（模块符号是 `t` 型，带真地址）或 `.rodata` 里的 vtable 指针拿到；`.rodata` 现有 dump 指针数为 0（同批次的坏 dump）。

## 6. `hpvs_proxy` 模板函数的分布（已 dump 部分，离线统计）

- 203 个模板函数全部位于 `0x1ab8 ~ 0xaf0c`。
- `vsm_begin_access`(0x17c0) 与 `vsm_end_access`(0x1a00) 成对出现 203 次，无遗漏、无单边调用。
- 派发槽分布（按 `mov 0x??(%rXX),%rYY` 立即数统计）：`0x30` 最常见（129），其次 `0x20`、`0x38`、`0x40`、`0x48`、`0x50`；对象 id 常见取自 `0x100` / `0x68` 二级偏移。
- 该分布说明钩子覆盖 VFS 的多个 vtable（inode/file/dentry/address_space/vm_ops），但**仅凭槽位偏移无法唯一定名**，必须靠 kallsyms 或 vtable 指针。

## 7. 模板函数结构统计（离线，来自现有 45KB dump）

- 203 个模板包装函数，长度 144 / 190 / 404 字节（min/中位/max）。
- 「空 fn 直接 `xor eax,eax; ret`（返回 0 = 视为成功）」只命中 **20/203**，不是全部。§3 里「空则跳过并返回 0」的表述必须收窄到这 20 个。
- 这 20 个的偏移：0x3ce4 0x3dbf 0x3e5a 0x3efa 0x3f98 0x4034 0x40ef 0x41b8 0x4254 0x66ef 0x67b4 0x6874 0x6934 0x69f1 0x6ab4 0x6b94 0x732a 0x73da 0x748f 0xaf0c
- 其余 183 个在空指针路径上有别的处理（多为跳到统一错误返回或直接跳过业务但不返回 0），逐函数名单待 root 取 kallsyms 后补。
