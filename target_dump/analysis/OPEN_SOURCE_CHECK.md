# 四个组件的开源来源核查

日期：2026-12-18

对象：目标内核 `6.6.95.bck.4-rc6-amd64` 中提取的四组组件：Elkeid（`elkeid.ko`）、HPVS（`hpvs_030507` + `hpvs_proxy`）、fmmap / virtio_fmmap、内建 `dev_pagemap_lazy`。

核查方法：结合目标模块的源码路径字符串、符号/函数名、日志前缀、导出符号与结构布局，对照 Linux 6.6.95 主线源码；并使用 web_search、GitHub API（`gh api search/code` / `search/repositories`，已登录账号）与 Sourcegraph 检索公开源码。

## 结论总览

| 组件 | 是否开源改版 | 判断 | 关键证据 |
|---|---|---|---|
| Elkeid | **是，明确的开源派生 + 定制** | 高置信度 | 与 `bytedance/Elkeid` 的 `driver/LKM` 同源；`pandaychen/elkeid_fork`（描述为 `a fork of elkeid[v1.9.1.9]`）commit `c2f2111eb86db71372d0118aea89699d425e6d1c`；目标源码路径 `/elkeid/elkeid-driver/src/trace_buffer.c`，函数 `smith_is_trusted_agent` 在公开 fork 中存在；目标另有 `trace_instance` 0x90 字节、`trace_set_control` `'O'` 调试分支、`CAP_SYS_MODULE` + comm 白名单、KMP next 表等定制 |
| HPVS（`hpvs_030507` + `hpvs_proxy`） | **未发现对应公开项目**；倾向 ByteDance 内部自研组件，底层大量复用 Linux 内核 FUSE/vduse/virtio 代码 | 中高置信度（基于公开检索未命中，非绝对证明） | 目标源码路径 `/data.system.ste.virtualization.bytevs_1.0.0.373/build/{core,proxy}/...`；日志前缀 `hpvs-3.5.7` / `hpvs-proxy-3.5.7`；模块字符串中无 `huawei`/版权/许可证/仓库地址；GitHub 仓库搜索 `hpvs virtualization` 仅命中 IBM HPVS 等无关项目，Sourcegraph 搜索 `hpvs_proxy` 无代码命中，GitHub 代码搜索无对应源码仓库 |
| fmmap / virtio_fmmap | **未发现公开来源**；倾向内部自研 | 中高置信度 | 目标源码路径 `fmmap/fmmap/kernel/fmmap_main.c`；仅见自研符号 `fmmap_reg_ops`、`fmmap_apply_pte`、`find_tg_by_mmid`、`FMMAP_IOC` 0x6d00-0x6d03；GitHub 代码搜索 `fmmap_reg_ops` / `fmmap_apply_pte` 均为 0，仓库搜索 `fmmap kernel` 为 0，Sourcegraph `fmmap_reg_ops` 为 0；使用的 GUP、mmu_notifier、`_PAGE_SPECIAL`、`apply_to_page_range`、virtio 均为 Linux 标准接口 |
| 内建 `dev_pagemap_lazy` | **未发现公开来源**；主线 Linux 6.6.95 上的内部扩展补丁 | 中高置信度 | 自定义文件 `mm/dev_pagemap_lazy.c` 与函数 `dev_pagemap_create_lazy` / `ensure_lazy` / `release_lazy`，开关 `virtio_pmem.lazy_pagemap=1`；GitHub 代码搜索 `dev_pagemap_ensure_lazy` 为 0，Sourcegraph 为 0；本地主线 6.6.95 源码/vmlinux 无该实现；openEuler StratoVirt 的 `virtio/pmem: add lazy rootfs loading support` 是主机侧用户态方案，思路相似但实现不同，不能作为来源证据 |

## 分项说明

### 1. Elkeid

- 确认是开源项目 **ByteDance Elkeid** 内核驱动的修改版：公开仓库 [bytedance/Elkeid](https://github.com/bytedance/Elkeid) 下 `driver/LKM`，另有已确认的 v1.9.1.9 fork [pandaychen/elkeid_fork](https://github.com/pandaychen/elkeid_fork)（commit `c2f2111eb86db71372d0118aea89699d425e6d1c`）。
- 目标保留了源码路径 `/elkeid/elkeid-driver/src/trace_buffer.c`，事件类型、ioctl 命令、过滤/PSAD/anti-rootkit 框架与公开源码高度一致；`smith_is_trusted_agent` 等函数名也出现在公开 fork 中。
- 不是原样编译：目标 `trace_get_control` 把进程信息填入 0x90 字节 `trace_instance`，`trace_set_control` 增加 `'O'` 调试打印，`smith_is_trusted_agent` 增加 `capable(CAP_SYS_MODULE)` 与 comm 白名单，规则结构引入 KMP next 表，版本字符串是未替换的 `LKM_VERSION` 字面量。
- 详细分析见 [Elkeid 详细报告](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/elkeid/REPORT.md>)。

### 2. HPVS（`hpvs_030507` + `hpvs_proxy`）

- 目标字符串只给出 `/data.system.ste.virtualization.bytevs_1.0.0.373/build/...` 构建路径与 `hpvs-3.5.7` / `hpvs-proxy-3.5.7` 日志前缀；提取的 rodata/data 中未见 Huawei/ByteDance 版权声明、许可证文本、仓库 URL 或作者信息。
- 模块包含的文件路径（`core/hpvs_fs/*.c`、`core/vduse/*.c`、`core/libvhost/vringh.c`、`core/libvirtio/virtio_ring.c`、`proxy/main.c`）显示其底层直接移植/裁剪了 Linux 内核的 FUSE、vduse、vringh、virtio_ring 相关代码；但 HPVS 的 PFS/bytevs 与 `hpvs_proxy` 热升级状态机在公开渠道未检索到对应项目。
- 因此：**不能确认为某个公开开源 HPVS 项目改名**；更可能是 ByteDance STE 内部 `bytevs/HPVS` 组件（含来自 Linux 内核 GPL 代码的移植）。此前报告中“华为 HPVS”的表述没有字符串证据，已更正。
- 详细分析见 [HPVS 详细报告](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/hpvs/REPORT.md>)。

### 3. fmmap / virtio_fmmap

- 源码路径 `fmmap/fmmap/kernel/fmmap_main.c` 与 `/dev/fmmap`、`FMMAP_IOC` 接口呈内部项目布局；核心符号 `fmmap_reg_ops`、`fmmap_apply_pte`、`find_tg_by_mmid` 在公开代码搜索中均无命中。
- `virtio_fmmap` 使用自定义 virtio device id `0x32`，通过 virtqueue 把 mmid/PFN 发给主机侧；这是典型的内部前后端配对协议，未找到公开实现。
- 设计中使用的 `get_user_pages`、`mmu_notifier`、`_PAGE_SPECIAL`、`apply_to_page_range` 与 virtio 都是 Linux 标准内核接口，属于正常的内核 API 使用，不是开源项目来源证据。
- 详细分析见 [fmmap 详细报告](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/fmmap/REPORT.md>)。

### 4. dev_pagemap_lazy

- 这是直接编进 `vmlinux` 的定制代码（`mm/dev_pagemap_lazy.c`），为 FS_DAX/virtio_pmem 增加 2MB subsection 级按需 vmemmap/`ZONE_DEVICE` 映射；主线 Linux 6.6.95 没有该实现。
- 公开检索无 `dev_pagemap_ensure_lazy` / `dev_pagemap_lazy` 代码命中；openEuler StratoVirt 的 lazy rootfs loading 是主机侧用户态加载优化，不是这份 guest 内核实现的来源。
- 因此判断为在主线 6.6.95 基础上添加的内部补丁，而非直接改自某个公开开源项目。
- 详细分析见 [dev_pagemap_lazy 详细报告](</home/zzx/projects/kata-kernel-dump/target_dump/analysis/devpagemap/REPORT.md>)。

## 检索限制

- “未发现公开来源”只表示公开检索未命中，不能绝对证明代码从未公开或完全独立编写；目标内部仓库不在公开索引中时也会出现该结果。
- 本次 GitHub API 在若干查询后触发未认证/账号速率限制；GitHub 代码搜索对符号分词和索引范围也有限制。Sourcegraph 部分查询返回 `backend-missing` 或分片上限提示；grep.app 返回 429。
- 唯一有直接、可核验公开源码对应关系的是 **Elkeid**；其余三组只能判定为“未见公开来源，倾向内部实现/内部扩展”。
