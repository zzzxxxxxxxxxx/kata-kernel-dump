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
