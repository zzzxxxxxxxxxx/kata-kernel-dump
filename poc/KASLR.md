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
