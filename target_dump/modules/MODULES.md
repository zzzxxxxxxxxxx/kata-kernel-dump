# 已加载模块的基址、段布局与符号表

目标机 `/proc/modules` 共 5 个自研/厂商模块（`CONFIG_MODULES=y`，全部 `Live`）。本目录给出每个模块的 `struct module` 地址、5 类内存段的 base/size 与全部符号的绝对运行时地址。

## 1. 基址表（运行时地址，size 单位字节）

| 模块 | `struct module` | TEXT | DATA | RO | RO_AFTER_INIT | core 合计 | `/proc/modules` |
|---|---|---|---|---|---|---|---|
| elkeid | `0xffff87ffc02d5d00` | `0xffff87ffc02b1000`+131072 | `0xffff87ffc02d2000`+32768 | `0xffff87ffc02db000`+49152 | `0xffff87ffc020c000`+4096 | 217088 | 217088 |
| hpvs_030507 | `0xffff87ffc02820c0` | `0xffff87ffc023e000`+229376 | `0xffff87ffc0277000`+114688 | `0xffff87ffc0294000`+114688 | `0xffff87ffc020a000`+4096 | 462848 | 462848 |
| hpvs_proxy | `0xffff87ffc0226dc0` | `0xffff87ffc0219000`+49152 | `0xffff87ffc0226000`+20480 | `0xffff87ffc022c000`+40960 | — | 110592 | 110592 |
| virtio_fmmap | `0xffff87ffc0211140` | `0xffff87ffc020f000`+4096 | `0xffff87ffc0211000`+4096 | `0xffff87ffc0213000`+4096 | — | 12288 | 12288 |
| fmmap | `0xffff87ffc0204300` | `0xffff87ffc0201000`+8192 | `0xffff87ffc0204000`+4096 | `0xffff87ffc0206000`+4096 | `0xffff87ffc0208000`+4096 | 20480 | 20480 |

`core 合计 = TEXT+DATA+RO+RO_AFTER_INIT`，与 `/proc/modules` 第二列 5/5 精确相等；`INIT` 段 5 个模块都已释放或无内容，不在表内。

静态（canonical）地址 = 运行时地址 + `0x7800_0000_0000`：

| 模块 | 静态 `struct module` | 静态 TEXT |
|---|---|---|
| elkeid | `0xffffffffc02d5d00` | `0xffffffffc02b1000` |
| hpvs_030507 | `0xffffffffc02820c0` | `0xffffffffc023e000` |
| hpvs_proxy | `0xffffffffc0226dc0` | `0xffffffffc0219000` |
| virtio_fmmap | `0xffffffffc0211140` | `0xffffffffc020f000` |
| fmmap | `0xffffffffc0204300` | `0xffffffffc0201000` |

## 2. 符号表

`module_symbols.map`：1,276 行，格式 `地址 类型 名字 大小 [模块]`，地址为**运行时绝对地址**。

| 模块 | `num_symtab` | 已绑定 | `/proc/kallsyms` | 差集 |
|---|---|---|---|---|
| elkeid | 282 | 281 | 285 | `anti_rootkit_init`、`kprobe_hook_init`、`kprobes_init`、`print_event_init` |
| hpvs_030507 | 683 | 681 | 681 | 无 |
| hpvs_proxy | 285 | 284 | 284 | 无 |
| virtio_fmmap | 9 | 8 | 8 | 无 |
| fmmap | 23 | 22 | 22 | 无 |
| **合计** | | **1,276** | **1,280** | 缺 4（全在 `.init`） |

绑定规则是**取交集**：符号名必须同时出现在该模块 `mod_kallsyms` 的字符串表与 `/proc/kallsyms` 的 `[模块名]` 集合里才写入，因此 1,276 条中没有任何一条是推测的。5 条地址重复来自 `init_module`/`cleanup_module` 与 `<mod>_init`/`<mod>_exit` 同址别名。

## 3. 验证依据

1. **段基址对得上已提取段**：实读每个 TEXT 前 64B 与 `extracted/<模块>.text.bin` 比对 —— hpvs_030507 / hpvs_proxy / virtio_fmmap / fmmap 逐字节一致；elkeid 仅在 offset +6 差 1 字节（live `0x90` vs 提取 `0x00`，热补丁留痕）。
2. **core 合计对得上 `/proc/modules`**：5 个模块、5 段相加，一字节不差。
3. **名字对得上 `/proc/kallsyms`**：4 个模块交集 100%，elkeid 281/285。

## 4. 定位过程（为什么只能这么做）

- **`/proc/kallsyms` 不可用**：即使 `kptr_restrict=0`，模块符号地址仍是全 `0`（厂商补丁）；`/sys/module/*/sections/*` 同样全 `0`。
- **`modules` 链表头是个没有名字的 `.bss` 变量**：`0xffff87ff82bb67a0`（静态 `0xffffffff82bb67a0`），`next`/`prev` 分别指向 elkeid 与 fmmap 的 `list`，靠 fmmap 的 `list.next` 反推得到。
- **入口藏在镜像 `.data` 里 24 个"被减过 slide"的指针中**：镜像 `.data` 整体减过 `0x7800_0000_0000`，模块指针被一起减，从 `0xffff87ffc0xxxxxx` 掉成 canonical 的 `0xffffffffc0xxxxxx`；加回 slide 即还原运行时地址。
- **旧结论被推翻**：模块区不在 `0xffff87ffc0000000`。那里只有约 56KB 映射（63 处 `0f1f440000`，即 `-mfentry` 的 nop，是代码但无模块标识串），而 5 个模块合计 823,296 B，塞不进去 —— 那是另一笔独立的 execmem 分配。
- **`mod_kallsyms`（`mod+0x390`）存的是绝对地址**：`symtab`/`num_symtab`/`strtab`/`typetab` 四元组直接可用，不需要再做 slide 换算。
- **小块读会被污染**：读 8/0x20/0x40 字节时，elkeid 的 `core_kallsyms` 会被读成它自己的段基址 `…c02d5d00`（结构体自身地址）。必须**一次性整块读 `struct module` 0x4c0 字节**，再用命中率校验（≥1/3 符号落在 TEXT 内）确认可信；hpvs_030507 与 hpvs_proxy 早前读成全 0 / 读失败都是这个原因。
- **读未映射页 = 每次 +2 oops 且进程被 SIGKILL**，所以"盲扫 vmalloc"不可行（本机 oops 计数已累积 100+）。

## 5. 仍未拿到

| 缺口 | 数量 | 说明 |
|---|---|---|
| elkeid `.init` 段函数 | 4 条 | `.init` 段启动后已被 buddy 释放，符号表条目同时消失，物理上取不到 |
| 模块的 `.init` 段字节 | 5 个模块 | 同上，已释放 |
| 运行态 slab / 页表 / 任务栈 | — | dump 天生拿不到 |

## 6. 与本目录其它文件的关系

- `extracted/*.bin`：早期从 dump 中切出的模块段（字节级修复的输入）。**各段可信度不同，不能一律标"损坏"**：`hpvs_030507.text` 自洽可用（0 条代码补丁）；`hpvs_proxy.text`（208 处零化）、`elkeid.text`（663 处）需先按各自 `analysis/*/REPORT.md` 修补。判别方法见第 7 节。
- `mods_table.txt`：`/proc/modules` 与 `/sys/module/*` 的原始采集。
- `module_bases.json`：`struct module` 地址与 5 类段 base/size 的机器可读版。
- `module_symbols.map`：本文第 2 节的完整符号清单。
- 上层镜像与符号表见 `../manifest.txt`、`../symbols/`。
- 数据符号补全（195 条语义符号 = 54 真名 + 141 内核函数指针槽、804 行数据引用地图）见 `../analysis/module-data/REPORT.md`，可复现脚本 `../analysis/module-data/scripts/recover_module_data_symbols.py`。

## 7. 判据：字节腐坏 vs 两次装载的重定位差

同一模块的两次 dump 逐字节不同，**不等于 dump 坏了**。实例：`extracted/hpvs_030507.text.bin`（16:13）与 `poc/logs/hpvs030507_mod.bin`（21:30）的前 229376 字节有 5604 处差异（2.4432%），但：

| 检验 | 结果 | 含义 |
|---|---|---|
| 指令条数（`skipdata`） | 两者都是 54596；`.byte` 都是 1 条 | 没有插入或删除 |
| 段内 `call` 目标差 | Δ=0，929 条 | 段内相对位移不受装载影响 |
| 跨内核 `call` 目标差 | Δ=+0x6000，3114 条 | 模块↔内核相对位置差 0x6000 |
| 指向 `hpvs_proxy` 的 RIP 引用 | Δ=−0x2000，274 条 | 与 `hpvs_proxy` 的相对位置差 0x2000 |
| 差异字节形态 | 多为 `0xaa→0xab` 这类 **+1 进位** | 是 rel32 加法进位，不是位翻转 |

即：同一份 `.ko` 在两次 boot 里被重定位到不同的相对位置。**跨模块、跨内核的位移常量不能跨 boot 混用**；模块内偏移（符号、段内引用）可以跨 boot 通用。混用的后果是跨模块引用偏 0x2000/0x6000，看起来像"整体错位"。

**判定一份模块 dump 是否错位，只看两条**：

1. 段内 `call` 命中 `module_symbols.map` 符号起点的比例（健康 ≈ 100%；真插/删 2 字节会跌到接近 0）。
2. 连续 `.byte` 段：`hpvs_030507.text` 54596 条指令中 `.byte` 仅 1 条、连续 ≥6 条 `.byte` 的段落 0 个。

**反例存档**：`hpvs_030507.text` 的 `0x64` 处两个 `00` 是指令 `c7 40 50 01 00 00 00`（`mov dword [rax+0x50],1`）的 imm32 高字节，不是多余字节；0x66 紧接 `48 89 50 10`，0x7c 是 `ret`，0x86 起下一个函数。若删掉这两个 `00`，0x66 起会解出 `push rax` / `adc byte ptr [rax-0x75], cl` 这类噪声。

**窗口坑**：`poc/logs/hpvs030507_mod.bin` 长 462848，但其后 233472 字节不含任何 rodata 串（`fuse`/`vduse`/`pfs_` 全 −1），不能当整段 `core_layout` 用；只可取其前 229376 字节当 `.text`。


## 8. 模块 dump 质量判据（更正此前一次误判）

判据：拿 `module_symbols.map` 里的函数地址当"落点"，检查 dump 对应偏移处是否是合法函数序言
（`f3 0f 1e fa` / `e8` / `55` / `48 89` / `48 83` / `0f 1f`）。这比逐字节对比更能区分"腐坏"与"跨启动重定位/补丁差异"。

实测（hpvs_030507，681 个函数符号）：

| dump | 符号落点合法 | 说明 |
|---|---|---|
| 旧 `hpvs_030507.text.bin` | **664/681 = 97.5%** | 可作为基准 |
| 本轮新读（`GAP_SKIP=0`） | 359/425 = 84.5% | 存在 1 字节错位（如 `0f 1f 44 00 00` 丢首字节） |

交叉验证：从旧 dump 随机取 20 个 32 字节窗口，在新 dump 中只命中 5 个（且位移均为 0）——
说明两次读取的内容差异来自**本次读取的腐坏**，而非模块变更。

另需注意：两次启动的模块基址不同（`0xc023e000` vs `0xc023a000` 量级差异），
直接按绝对偏移对比会整体错位，必须先按各自 `.text` 起点归一化再比。
