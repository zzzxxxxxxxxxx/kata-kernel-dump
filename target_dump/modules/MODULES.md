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

- `extracted/*.bin`：早期从损坏 dump 中切出的模块段（字节级修复的输入）。
- `mods_table.txt`：`/proc/modules` 与 `/sys/module/*` 的原始采集。
- `module_bases.json`：`struct module` 地址与 5 类段 base/size 的机器可读版。
- `module_symbols.map`：本文第 2 节的完整符号清单。
- 上层镜像与符号表见 `../manifest.txt`、`../symbols/`。
