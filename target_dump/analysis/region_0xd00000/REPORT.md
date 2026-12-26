# 0xd00000–0x1000000 区间补读报告

结论先行：**这 3 MB 不是缺页，也不是零；它是 int3(`0xcc`) 填充区。旧 dump 里该区段的
`0x00` 是 calloc 残留，不是真实内容。** 但基于「链名 C 字符串」的任意读原语在原理上
读不完这段，详见下文。

## 1. 复现环境

补读在一台**新的豆包办公云主机**上做，宿主/内核与出 dump 那台同构建
（`6.6.95.bck.4-rc6-amd64`，`STE-Kernel@ByteDance` 2026-11-19）。但这台的安全
profile 与上一台完全不同：

| 项 | 上一台 | 本台 |
|---|---|---|
| `CapBnd` | `0xa80c25fb` | `0x1ffffffffff`（含 SYS_ADMIN/SYS_MODULE/SYS_RAWIO/BPF/PERFMON/SYSLOG） |
| 内核 text 基址 | `0xffffffff81000000`（链接基址，该机可直接读到） | 顶层 512 GB 的 `PGD[511]` 全空，链接基址不在此处 |
| `page_offset_base` | `0xffff800000000000` | `0xffff800000000000`（由 oops 寄存器反推，已用 `startup_64` 验签） |
| `kallsyms` / `/sys/module/*/sections` / `/proc/modules` / `vmallocinfo` | 地址为 0 | 同为 0 或被 `%p` 哈希 |
| debugfs / tracefs | 缺 CAP_SYS_ADMIN，挂不上 | 有 CAP_SYS_ADMIN 仍 `EACCES`（策略封禁，tmpfs 可挂） |
| `perf_event_open` | — | 即使 root + CAP_PERFMON 仍 `EPERM` |
| `cpu_entry_area` / vsyscall | 可读 | `PGD 0`，整个未映射 |

因此原 PoC 依赖的 `kbase=0xffffffff81000000` 锚点在此机必然踩空（oops 落在
`strlen+0x0`，`CR2=<锚点>+3`，即 marker[0] 的偏移 3）。

## 2. 打通读取

给 `poc/kdump.c` 加了两个环境开关（`LAX`、`SPRAY_BASE`），用**架构固定且经验证映射**
的地址作 spray 锚点，绕开未知 text 基址：

```
LAX=1 SPRAY_BASE=0xffff800001000000 \
RANGES="<page_offset_base+phys>:<len>" OUTDIR=<dir> ./kdump_lax
```

验签：读 `0xffff800001000000` 得 `fc 0f 01 15 a0 2b 26 03 b8 10 00 00 00 8e d8 8e c0 …`
= `cld; lgdt` → `startup_64`，与仓库内 dump 的 offset 0 逐字节一致。

## 3. 补读结果

- 可读内容止于段内偏移 `0x16e9b`（镜像偏移 `0xd16e9b`，93 851 字节）。
- 之后以 4 KB 步进探了 729 个点，**全部**因「到下一个 NUL 的距离超出内核
  `nla_put_string` 所能承载的长度」而被内核跳过（`missing`），不是缺页——进程从未
  因 fault 被杀。
- 换 `GAP_SKIP=0` 关闭 `0xcc` 填充后该区段输出全 `0x00` 并报 `stalled`，说明此前的
  `0xcc` 是工具填充而非内容。
- 唯一可复现的页首样本 `0xe00000`：连续两次读到 `18 00` + **290 个真实 `0xcc`**，
  在 `0xe00124` 处遇 NUL。这是「该区段由 int3 填充、NUL 极稀疏」的直接证据。
- 边界 `0x2000000` 读回 `.rodata` 字符串：`initcall_blacklist`、`do_initcalls`、
  `print_unknown_bo…`，与 `.text`/`.rodata` 的分界吻合。
- 可读前缀与旧 dump 逐字节比对：93 851 字节中仅 **29 字节**不同（读取毛刺），其余完全一致。

## 4. 为什么补不完

读原语只有一条出口：把目标地址写进被 UAF 的 `nft_chain->name`，由
`nla_put_string(skb, NFTA_VERDICT_CHAIN, name)` 触发 `strlen` 再回显。
它是 C 字符串语义：

- 遇到 `0x00` 就停（可以逐字节推进，只是慢）；
- 若到下一个 `0x00` 的距离超过 netlink skb 容量，`nla_put` 失败，整条规则被跳过，
  该地址**完全读不到**。

int3 填充区恰好是「几 KB 甚至更大范围没有 `0x00`」，正好命中第二种情况。
二进制通道（`chain->udata` + `udlen`，一次可搬大块）在 UAF 场景下不可用：GETCHAIN
走链表遍历，而该 chain 已被摘除出链表（`-ENOENT`）。要读完这段，必须先拿到任意
**写**原语把 chain 重新挂回链表，或换一个仍留在链表里的可劫持对象。

## 5. 早期对 direct.bin 的修改（该文件已删除，字节已并入 kimage.full.bin）

| 区间（镜像偏移） | 处理 | 性质 |
|---|---|---|
| `0x000000`–`0xd16e9b` 中的 `0xd00000`–`0xd16e9b` | 用本次实测覆盖（29 字节变化） | 实测 |
| `0xd16e9b`–`0x1000000` | 填 `0xcc`（int3） | 推断（有 290 字节样本 + 无 NUL 性质支撑） |
| `0xe00000`–`0xe00124` | 覆写实测的 292 字节 | 实测 |

新 sha256：`ae315e91656b4dba4b381071e103be8752f783134511040db1069922316539c8`
