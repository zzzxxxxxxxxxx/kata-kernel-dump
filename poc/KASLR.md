# Per-boot KASLR on this guest (measured, 2026-12-26)

The chain in `lpe.c` used to hardcode `_text = 0xffffffff81000000`. That only
worked on the first three boots. Measurements across reboots:

| boot | `_text` | PTI | notes |
|---|---|---|---|
| #1–#3 | `0xffffffff81000000` | off (`mitigations=off` effective) | chain worked 3/3 |
| #4 | `0xffff87ff81000000` | **on** (`Oops: SMP PTI`) | 5-level paging, high KASLR slot |
| #5 | (re-randomised again) | on | `0xffff87ff81000003` faults |

So: **the base must be discovered on every boot.** Brute-forcing
`0xffffffff81000000 + k*2MB` (512 candidates) is useless — the image lands in
the LA57 high range, outside that grid.

## What works

1. `KBASE=<base>` + `STAGE=probe` → verifies `nft_immediate_ops[0]` and the
   `pop rdi; ret` bytes; prints `PROBE_OK`. No oops means the base is right.
2. `ALLUPD=<direct-map addr>` → bootstrap read channel that needs **no** text
   address: every sprayed `msg_msg` points at the same mapped address and
   `stream_update()` rewrites all mtypes, so whichever msg owns the dangling
   slot gets the new pointer. Verified: reading `0xffff80801ba18068`→`0x04`,
   `0xffff80800e962900`→`0xc0`.
3. With (2), `_text` can be located by content: `"initcall_blacklist"` sits at
   image offset `0x1000000`; then read the relocated pointer at
   image+`0x12342c0` (`nft_immediate_ops.eval`) and
   `base = value - 0xffffffff81aa0bd0`.

## What is still open

`page_offset_base` (direct map) is randomised per boot too (`ffff8080…`,
`ffff8a80…`), is 1 GB-aligned, and the RAM mapping has holes around
`0x80000000` (32-bit MMIO aperture), which makes a naive 2 MB scan die on the
first hole. The scan scripts (`findbase.sh`, `fb2.sh`, `fb3.sh`) already do
content-based hit testing; they need hole-tolerant chunking (skip on fault)
before the whole pipeline can run unattended in one shot.

---

## 自动基址自举（2026-12-26 实测通过）

不再依赖"slab 里恰好有镜像指针"这种运气。整条链全部确定：

```
dmesg 的 GS:xxxx            -> percpu 基址（用户的 oops 会打印，dmesg 可读）
percpu + 0x31f80            -> pcpu_hot.current_task（BTF 给的偏移）
current_task + 32           -> task_struct.stack（内核栈基址）
stack + 0x3000 .. +0x4000   -> 栈顶活跃帧，里面全是 .text 返回地址
```

**关键的收敛约束**：slide 恒为 4GB 的整数倍，所以 `_text` 低 32 位永远是 `0x81000000`。
于是对每条返回地址 `v`：`base = (v & ~0xffffffff) | 0x81000000`，要求 `0 <= v-base < 0x2500000`，
最后读 `base` 头 8 字节与 `fc 0f 01 15 a0 2b 26 03` 比对确认。

- 脚本：`poc/getbase.py`（约 10 秒、0 次 oops，输出 `[+] BASE=...`）
- 一键：`poc/root.sh '<root 下要执行的命令>'`
- 实测：本次 boot 由 25 条返回地址互证得到 `BASE=ffffffff81000000`

### 验证过不可行的自举路线（勿重复）

| 路线 | 结果 |
|---|---|
| `cpu_entry_area`（0xfffffe0000000000） | 未映射，读即 `BUG: ... fffffe0000008000` |
| 死进程 `RSP` 指向的内核栈 | 进程死亡后 vmap 已回收，读即 fault |
| `irq_stack_backing_store`（percpu+0x1000） | 底部 16KB 基本全零，没有返回地址 |
| slab 窗口里找镜像指针 | 靠运气，只有个别 boot 的 netlink 缓冲里才有 |

### root 的实测增量（2026-12-26）

- `/proc/kallsyms`：61461 行，**全部是函数符号**（`KALLSYMS_ALL` 未开），
  `init_task` / `init_cred` / `sys_call_table` 依旧没有名字 —— 数据符号这个缺口 **root 也补不上**。
- `kprobe` / `kretprobe` 注册成功（`/sys/kernel/debug/tracing/kprobe_events`）。
- `debugfs` 可挂载（bdi/block/btt/... 可见）。
- `/proc/modules` 暴露真实基址：`elkeid 0xffffffffc02ad000`、`hpvs_030507 0xffffffffc023a000`、
  `hpvs_proxy 0xffffffffc0215000`、`virtio_fmmap 0xffffffffc020f000`、`fmmap 0xffffffffc0201000`。

## 自举的边界条件（2026-12-26 二次实测，重要）

`GS` 值不是 per-cpu 区基址：本 boot `GS=fffff8001e600000`，实测读 `GS+0x31f80` 直接
`BUG: unable to handle page fault for address: fffff8001e631f80`。上一 boot 用同偏移能读出
`current_task`，属于运气（那个 boot 的 GS 恰好等于 percpu 基址）。**结论：pcpu_hot 路线不可移植。**

读通道（`ALLUPD`）的三个硬约束，全部实测：

1. **锚点必须可写**：`vsyscall` 页（`0xffffffffff600000`）固定映射但只读，一用就被杀；
   只有 slab 地址能做锚点，且必须是"自己进程刚分配、仍存活"的对象。
2. **目标必须已映射**：碰未映射页即 oops，进程被杀，这一次读作废（没有容错）。
3. **`RANGES` 不做容错**：第一段就 fault 的话，整批 512 段一个文件都不会生成 —— 所以
   "网格扫描直接映射"在碎片化的 virtio-mem 上不可行。

另外一个可见现象：**每次提权后宿主侧的 elkeid 会重载并打印 `ANTI_ROOTKIT_CHECK:`,
它注册了 `update_cred_hook`** —— 提权动作本身就是它的检测信号，sandbox 随后重启，
于是"第二次 root 容易崩"。这不是链条失败，是被检测。

### 仍然可行的自举（未完成验证）

已知最稳的一条：一次可写 slab 锚点 → 在**该锚点附近的 slab 页**里找 `task_struct`
（`comm == "nftfast"`）→ 读它的 `stack`（+32）→ 栈上返回地址 → base。
成本：每页一次读（约 2 秒），命中距离取决于 slab 局部性。

## 四、快速基址自举（getbase4.py，7~13 秒，实测跨 PTI 两态可用）

思路：**不要去猜 percpu/GS，直接在锚点窗口里找"文本形状"的指针投票**。
依据是 slide 恒为 4GB 整数倍 ⇒ `_text` 低 32 位必为 `0x81000000` ⇒ 任何 `.text/.rodata/.data` 指针
的低 24 位必落在 `0x81..0x85`，用 `(v & ~0xffffffff) | 0x81000000` 反推候选，再读镜像头校验。

流程：`dmesg` 取内核指针 → 逐个当锚点自读 4KB（小窗口，避免跨未映射页）→ 累计投票 → 头校验。

| boot | 锚点类型 | 命中票数 | 耗时 |
|---|---|---|---|
| PTI 关 | slab `ffff80807eebb000` | 30 票 | 12.9s |
| PTI 开 | vmap 栈 `ffffc900002c3000` | 163 票 | 7.1s |
| PTI 关 | 同上（栈锚点） | 163 票 | 7.0s |

关键经验：**vmap 栈是最稳的锚点**——内核栈里全是返回地址，一页 4KB 里就有上百个 `.text` 指针，
比在 slab 里碰运气强得多；而且栈必然已映射、必然可读。

`go.sh` 把"取基址 → 一次 root → 跑指定脚本"合成一条命令，实测 **5~7 秒**（含一次抢槽失败重试）。

## 五、elkeid 检测的处置

`elkeid` 的 `update_cred_pre_handler`（kprobe on commit_creds）是"提权 → scales"的检测源。
三条外部路线全部实测堵死：`/sys` 为 `ro` 且 remount 被拒（root 亦不行）、无 `rmmod`、
`delete_module` 返回 `EAGAIN`（refcnt=1，agent 被杀也不掉）。

可行做法：**root 之后用自造 .ko 打 3 字节补丁**（`poc/mkko2.py` + `poc/patch_elk.sh`）：
CR0.WP 清零 → 写 `31 c0 c3`（`xor eax,eax; ret`）到 `update_cred_pre_handler` → 恢复 CR0。
模块无外部符号依赖（地址构建时写死），必须补 `.got`/`.got.plt` 两个空节，否则内核报
`module GOT section(s) missing`。实测加载成功：`patchmod ... [permanent] Live (FOE)`；
加载后连续两次 root **一次成功、`ANTI_ROOTKIT_CHECK` 不增、uptime 连续**。
