# hpvs_030507 ioctl 入口越权面审计

基准：`target_dump/modules/extracted/hpvs_030507.text.bin`（符号落点合法率 97.5%）+ `module_symbols.map`
方法：逐函数反汇编，取 `call` 目标按符号表解析，定位所有 `_copy_from_user` / `_copy_to_user` / `memdup_user` / `__kmalloc`。

## 1. 入口层：全部定长拷贝，无"长度直传"缺陷

| 函数 | copy_from_user 点数 | 拷贝长度 | 与 `_IOC` size 位 |
|---|---|---|---|
| `vduse_ioctl` | 5 | 0x100 / 0x140 / 0x40 / 0x28 / 0x28 | 一致 |
| `vduse_dev_ioctl` | 7 | 0x30 / 0x4 / 0x30 / 0x20 / 0x30 / 0x8 / 0x30 | 一致 |
| `vduse_virtio_ioctl` | 2 | 0x100 / 0x102 | 一致 |
| `fuse_do_ioctl` / `fuse_file_ioctl` / `fuse_ioctl_common` | 0 | — | 走 iovec，不经 copy_from_user |
| `ops_flags_ioctl` | 2 | 0x… | 定长 |
| `hpvs_compat_ptr_ioctl` | 0 | — | 11 字节，仅指针转换 |

所有长度都是立即数、先落到栈缓冲区，未发现把用户 `len` 直接当拷贝长度。

## 2. 已排除的整数溢出候选（cmd = 0xc0288126）

反汇编链（`vduse_ioctl` +0x650 起）：

```
copy_from_user(&stk, arg, 0x28)      ; cmd 0xc0288126 writes 0x28 结构
rax = [stk+0x00]                     ; 用户提供的 64 位长度
r8  = (rax + 0xfff) & ~0xfff         ; 页对齐
[rsp+0x10] = r8
d1dd: edi = (u32)[rsp+0x10]          ; 低 32 位
d1e6: rdi <<= 6                      ; 每项 64 字节
d1ea: __kmalloc(rdi, 0xdc0)
d291: cmp 0x10(%rsp), %r13d ; jb ... ; 循环上限 = 同一个 32 位值
d2b7: rdx = (s64)count << 6
d2bb: cmp $0x7fffffff, %rdx ; ja err ; 回写前显式 2GB 上限
d2cb: _copy_to_user(...)
```

结论：**分配大小、循环上限、回写长度三者同源（同一个 32 位截断值），且有 2GB 显式上限**，
截断不造成"分配偏小 / 写入偏多"，不构成堆溢出。仅有的语义副作用是 len ≥ 4GB 时按 4GB 取模处理，
属逻辑缺陷而非内存破坏。`kmalloc` 失败路径有 `test rax; je err` 判定，无空指针继续执行。

## 3. 仍待核对

- `0x26d30e`：`memdup_user(用户指针, %eax)`，长度来自 0x140 结构的 16 位字段（天然有界，待最终确认字段宽度）。
- 字段级语义校验（如 `0xc0408125` 分支里 `cmpw`/`testb` 标志位）未逐条展开。
