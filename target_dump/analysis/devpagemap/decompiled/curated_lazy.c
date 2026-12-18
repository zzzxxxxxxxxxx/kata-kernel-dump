/*
 * curated_lazy.c — 根据目标内核反汇编/Ghidra 输出人工整理的 dev_pagemap_lazy 行为级伪代码
 * 目标: 6.6.95.bck.4-rc6-amd64 (GCC 12.2.0)，运行时基址 0xffff87ff81000000
 * 注意: 这不是厂商原始 C 源码，也不保证逐行等价；仅用于清晰説明控制流与状态机。
 * 原始 Ghidra 输出见同目录 c/*.c，精确指令见 ../artifacts/patches.json 对应地址。
 */

/* ---------- 关键结构（来自干净 BTF） ----------
struct dev_pagemap {                         /* size 0x98 */
    struct vmem_altmap altmap;               /* 0x00, size 0x30 */
    struct percpu_ref ref;                   /* 0x30 */
    struct completion done;                  /* 0x40 */
    enum memory_type type;                   /* 0x60: PRIVATE=1, COHERENT=2, FS_DAX=3 */
    unsigned int flags;                      /* 0x64: bit1 为本供应商 lazy 标志(本文暂命名 PGMAP_FL_LAZY) */
    unsigned long vmemmap_shift;             /* 0x68 */
    const struct dev_pagemap_ops *ops;       /* 0x70 */
    void *owner;                             /* 0x78 */
    int nr_range;                            /* 0x80 */
    union { struct range range; ... };       /* 0x88: range.start@0x88, range.end@0x90 */
};

struct dev_pagemap_lazy {                    /* size 0x78 */
    struct dev_pagemap *pgmap;               /* 0x00 */
    unsigned long start_pfn;                 /* 0x08 */
    unsigned long end_pfn;                   /* 0x10 */
    unsigned long nr_subsections;            /* 0x18: (end_pfn-start_pfn)>>9, 每个 subsection=512 页=2MB */
    unsigned long *ready;                    /* 0x20: bitmap, 每 bit 表示一个 2MB subsection */
    struct xarray active;                    /* 0x28: xa_lock@0x28, xa_flags@0x2c, xa_head@0x30 */
    struct mutex lock;                       /* 0x38 */
    atomic_long_t active_subsections;        /* 0x58 */
    atomic_long_t failures;                  /* 0x60 */
    struct dev_pagemap_lazy_sysfs *sysfs;    /* 0x68; 对象首字段为 kobject, lazy 指针在 +0x40 */
    bool dying;                              /* 0x70 */
    int nid;                                 /* 0x74 */
};

struct dev_pagemap_lazy_sysfs {              /* size 0x48 */
    struct kobject kobj;                     /* 0x00 */
    struct dev_pagemap_lazy *lazy;           /* 0x40 */
};

enum dev_pagemap_lazy_stat {
    DEV_PAGEMAP_LAZY_TOTAL_SUBSECTIONS = 0,
    DEV_PAGEMAP_LAZY_ACTIVE_SUBSECTIONS = 1,
    DEV_PAGEMAP_LAZY_ACTIVE_BYTES = 2,
    DEV_PAGEMAP_LAZY_FAILURES = 3,
};
*/

/* ---------- sysfs / 统计 ---------- */

int dev_pagemap_add_lazy_stats(struct dev_pagemap_lazy *lazy, const char *name)
/* 0xffff87ff81360cc0 */
{
    struct dev_pagemap_lazy_sysfs *lazy_sysfs;
    int ret;

    if (!lazy) return -EINVAL;
    /* 全局变量 @0xffff87ff83605cb0: sysfs 父 kobject 指针；dump 值为 0xffff80000489ec40 */
    if (!lazy_pagemap_kobj) return -ENODEV;
    if (!name || !*name) return -ENODEV;

    lazy_sysfs = kmalloc_trace(cache_0x34fba8, 0xdc0 /*GFP_KERNEL|__GFP_ZERO*/, 0x48);
    if (!lazy_sysfs) return -ENOMEM;
    lazy_sysfs->lazy = lazy;
    ret = kobject_init_and_add(&lazy_sysfs->kobj, &lazy_ktype_0x12ad840,
                               lazy_pagemap_kobj, "%s", name);
    if (ret) {
        kobject_put(&lazy_sysfs->kobj);
        return ret;
    }
    lazy->sysfs = lazy_sysfs;
    return 0;
}

ssize_t dev_pagemap_lazy_stat_show(struct kobject *kobj,
                                  struct dev_pagemap_lazy_attribute *attr, char *buf)
/* 0xffff87ff81360c30 */
{
    struct dev_pagemap_lazy *lazy = container_of(kobj, struct dev_pagemap_lazy_sysfs, kobj)->lazy;
    u64 v;
    switch (attr->stat) {
    case TOTAL_SUBSECTIONS:   v = lazy->nr_subsections; break;
    case ACTIVE_SUBSECTIONS:  v = lazy->active_subsections; break;
    case ACTIVE_BYTES:        v = lazy->active_subsections << 15; break; /* 代码事实: <<15=32KB/份，而实际每份=2MB，见报告中的口径不一致说明 */
    case FAILURES:            v = lazy->failures; break;
    default:                  v = 0; break;
    }
    return sysfs_emit(buf, "%llu\n", v);
}

void dev_pagemap_lazy_sysfs_release(struct kobject *kobj)
/* 0xffff87ff81360c10 */
{
    kfree(kobj); /* NOP; jmp kfree @0xffff87ff812dc810 */
}

void dev_pagemap_lazy_percpu_release(struct percpu_ref *ref)
/* 0xffff87ff81360c20: NOP; add rdi,0x10; jmp complete @0xffff87ff81139c90 */
{
    complete((struct completion *)((char *)ref + 0x10)); /* &pgmap->done, 因 ref 在 pgmap+0x30 */
}

/* ---------- create_lazy: 初始化/登记，占位整个 DAX range 但不建 struct page ---------- */

struct dev_pagemap_lazy *dev_pagemap_create_lazy(struct dev_pagemap *pgmap, int nid, void **kaddr)
/* 0xffff87ff81360d80, body 0x360d86 */
{
    struct dev_pagemap_lazy *lazy;
    unsigned long start_pfn = pgmap->range.start >> 12;
    unsigned long end_pfn   = (pgmap->range.end >> 12) + 1;
    unsigned long nsub, size;
    struct mhp_params params;
    struct resource *res;
    int ret;
    bool has_entry = false;

    if (end_pfn <= start_pfn || ((end_pfn - start_pfn) & 0x1ff) || (start_pfn & 0x1ff))
        return ERR_PTR(-EINVAL);

    lazy = kmalloc_trace(cache_0x34fbd8, 0xdc0, 0x78);
    if (!lazy) return ERR_PTR(-ENOMEM);
    nsub = (end_pfn - start_pfn) >> 9; /* 512 页 = 2MB 为一节 */
    lazy->pgmap = pgmap;
    lazy->start_pfn = start_pfn;
    lazy->end_pfn = end_pfn;
    lazy->nr_subsections = nsub;
    lazy->nid = nid;
    /* 同一地址 0xffff87ff83605cb0 在 create_lazy 被用作 lockdep key 实参；仅以地址作键 */
    mutex_init(&lazy->lock, "&lazy->lock", key_0x3605cb0);
    lazy->active.xa_head = NULL; lazy->active.xa_flags = 0;
    lazy->ready = kzalloc(BITS_TO_LONGS(nsub) * sizeof(unsigned long), 0xdc0);
    if (!lazy->ready) { ret = -ENOMEM; goto err_free_lazy; }

    /* 只接受 FS_DAX(3)、单 range、vmemmap_shift=0、flags bit0=0 */
    if (pgmap->type != MEMORY_DEVICE_FS_DAX || pgmap->nr_range != 1 ||
        pgmap->vmemmap_shift != 0 || (pgmap->flags & 1)) { ret = -EINVAL; goto err_free_ready; }
    size = (pgmap->range.end + 1) - pgmap->range.start;
    if ((pgmap->range.start & 0x1fffff) || (size & 0x1fffff)) { ret = -EINVAL; goto err_free_ready; }
    if (region_intersects(pgmap->range.start, size, 0x200, 0) != 1) { ret = -ENOENT; goto err_free_ready; }

    /* params.pgprot = cc_mkdec(PAGE_KERNEL 0x8000000000000163 | sme_me_mask & __default_kernel_pte_mask) */
    memset(&params, 0, sizeof(params));
    params.pgprot = cc_mkdec((0x8000000000000163UL | sme_me_mask) & __default_kernel_pte_mask);
    params.pgmap = pgmap;

    init_completion(&pgmap->done); /* __init_swait_queue_head(&done.wait, "&x->wait", key) */
    ret = percpu_ref_init(&pgmap->ref, dev_pagemap_lazy_percpu_release, 0, 0xcc0);
    if (ret) { /* 若调用者提供 kaddr, *kaddr=ERR_PTR(ret); 只释放 lazy/ready */ goto err_free_ready; }

    pgmap->flags |= 0x2; /* PGMAP_FL_LAZY */
    devmap_managed_enable_get(pgmap); /* type==3 时 static_branch_inc(&devmap_managed_key) */

    has_entry = pgmap_array_has_entry(start_pfn) || pgmap_array_has_entry(end_pfn);
    if (has_entry) { ret = -ENOMEM; goto err_unwind; }
    ret = pgmap_array_insert(&pgmap->range, pgmap);
    if (ret) goto err_unwind;

    ret = track_pfn_remap(NULL, &params.pgprot, start_pfn, 0, size);
    if (ret) goto err_array_insert;
    if (!mhp_range_allowed(pgmap->range.start, size, true)) { ret = -EINVAL; goto err_untrack; }

    mem_hotplug_begin();
    /* 逐个 128MB(2^27 bytes) 的 mem_section 检查: section 存在且 !SECTION_IS_EARLY(bit3) */
    for (sec = pgmap->range.start >> 27; sec <= pgmap->range.end >> 27; sec++) {
        struct mem_section *ms = __nr_to_section(sec);
        if (!ms || (ms->section_mem_map & SECTION_IS_EARLY)) {
            mem_hotplug_done(); ret = -EINVAL; goto err_untrack;
        }
    }
    /* arch_add_memory 的直接映射部分: init_memory_mapping(start, end, params.pgprot) */
    ret = vendor_81072690(nid, pgmap->range.start, size, &params);
    if (ret) { mem_hotplug_done(); goto err_untrack; }
    mem_hotplug_done();

    if (kaddr) *kaddr = (void *)(page_offset_base + pgmap->range.start);
    return lazy;

err_untrack:
    untrack_pfn(NULL, start_pfn, size, true);
err_array_insert:
    pgmap_array_delete(&pgmap->range);
err_ref:
    if (pgmap->flags & 0x2) {
        percpu_ref_kill_and_confirm(&pgmap->ref, NULL);
        wait_for_completion(&pgmap->done);
        percpu_ref_exit(&pgmap->ref);
        pgmap->flags &= ~0x2;
        devmap_managed_enable_put(pgmap);
    }
err_free_ready:
    kfree(lazy->ready);
    xa_destroy(&lazy->active);
err_free_lazy:
    kfree(lazy);
    return ERR_PTR(ret);
}

/* ---------- ensure_lazy: 按需弹出 2MB subsection 的 struct page/vmemmap ---------- */

int dev_pagemap_ensure_lazy(struct dev_pagemap_lazy *lazy, unsigned long start_pfn, unsigned long nr_pages)
/* 0xffff87ff813611f0 */
{
    unsigned long end_pfn, first, last, idx;
    int ret = 0;

    if (!lazy || !nr_pages) return -EINVAL;
    if (start_pfn < lazy->start_pfn || start_pfn + nr_pages < start_pfn ||
        start_pfn + nr_pages > lazy->end_pfn) return -ERANGE;

    first = (start_pfn - lazy->start_pfn) >> 9;
    last  = (start_pfn + nr_pages - 1 - lazy->start_pfn) >> 9;
    for (idx = first; idx <= last; idx++) {
        if (test_bit(idx, lazy->ready)) continue;
        mutex_lock(&lazy->lock);
        if (test_bit(idx, lazy->ready)) { mutex_unlock(&lazy->lock); continue; }
        if (lazy->dying) { mutex_unlock(&lazy->lock); return -ENOENT; }
        if (xa_load(&lazy->active, idx) != NULL) BUG(); /* 索引应刚被占位 */

        /* 保存 current->flags 并置位 0x80000，失败/成功后恢复 */
        old_flags = current->flags; current->flags |= 0x80000;
        spin_lock(&lazy->active.xa_lock);
        err = __xa_cmpxchg(&lazy->active, idx, NULL, XA_ZERO_ENTRY, 0xcc0);
        spin_unlock(&lazy->active.xa_lock);
        if (xa_is_err(err)) { ret = xa_err(err); goto fail_restore; }

        entry = kmalloc_trace(cache_0x34fbb8, 0xdc0, 0x80008);
        if (!entry) { ret = -ENOMEM; goto fail_unreserve; }
        pfn = lazy->start_pfn + idx * 0x200;
        entry[0] = pfn;
        mem_hotplug_begin();
        nid = lazy->nid < 0 ? numa_mem_id() : lazy->nid;
        ret = vendor_813357f0(nid, pfn, lazy->pgmap); /* 为 512 页建立/初始化 vmemmap 与 struct page */
        if (ret) { mem_hotplug_done(); kfree(entry); goto fail_unreserve; }
        zone = &NODE_DATA(nid)->node_zones[ZONE_DEVICE];
        move_pfn_range_to_zone(zone, pfn, 0x200, NULL, MIGRATE_MOVABLE);
        memmap_init_zone_device(zone, pfn, 0x200, lazy->pgmap);
        old = xa_store(&lazy->active, idx, entry, 0x800);
        if (xa_is_err(old)) BUG();
        percpu_ref_get_many(&lazy->pgmap->ref, 0x200); /* percpu 计数或 atomic data->count */
        vendor_81335ac0(pfn, 1); /* subsection map 置位 */
        mem_hotplug_done();
        current->flags = (current->flags & ~0x80000) | old_flags;
        set_bit(idx, lazy->ready);
        atomic_long_inc(&lazy->active_subsections);
        mutex_unlock(&lazy->lock);
        continue;

fail_unreserve:
        spin_lock(&lazy->active.xa_lock);
        __xa_cmpxchg(&lazy->active, idx, XA_ZERO_ENTRY, NULL, 0);
        spin_unlock(&lazy->active.xa_lock);
fail_restore:
        current->flags = (current->flags & ~0x80000) | old_flags;
        atomic_long_inc(&lazy->failures);
        mutex_unlock(&lazy->lock);
        return ret;
    }
    return 0;
}

/* ---------- release_lazy: 停止新分配，回收所有已 ensure 的 subsection，拆除登记 ---------- */

void dev_pagemap_release_lazy(struct dev_pagemap_lazy *lazy)
/* 0xffff87ff81361660, 结束于 0x3618df (0x3618e0 起为 memfd_create，不属于本函数) */
{
    unsigned long bit, active_pages = 0, idx;
    void *entry;

    if (!lazy) return;
    if (lazy->sysfs) {
        kobject_del(&lazy->sysfs->kobj);
        kobject_put(&lazy->sysfs->kobj);
        lazy->sysfs = NULL;
    }
    mutex_lock(&lazy->lock);
    lazy->dying = true;
    for_each_set_bit_from(bit, lazy->ready, lazy->nr_subsections) {
        active_pages += 0x200;
        clear_bit(bit, lazy->ready);
    }
    mutex_unlock(&lazy->lock);

    percpu_ref_kill_and_confirm(&lazy->pgmap->ref, NULL);
    if (active_pages) percpu_ref_put_many(&lazy->pgmap->ref, active_pages);
    wait_for_completion(&lazy->pgmap->done); /* 回调 dev_pagemap_lazy_percpu_release -> complete */

    /* 遍历 active xarray，逐个拆除已建立的 subsection */
    idx = 0;
    while ((entry = xa_find(&lazy->active, &idx, ~0UL, 0x80008)) != NULL) {
        unsigned long pfn = *(unsigned long *)entry;
        mem_hotplug_begin();
        vendor_81335ac0(pfn, 0);
        erased = xa_erase(&lazy->active, idx);
        pfn = *(unsigned long *)erased;
        page = (struct page *)(vmemmap_base + pfn * 0x40);
        zone = &NODE_DATA(page_to_nid(page))->node_zones[page_zone_id(page)];
        remove_pfn_range_from_zone(zone, pfn, 0x200);
        vendor_81335b40(pfn);
        mem_hotplug_done();
        kfree(erased);
        atomic_long_dec(&lazy->active_subsections);
        /* 下一次 xa_find_after(&lazy->active, &idx, ~0UL, 0x80008) */
    }

    mem_hotplug_begin();
    kernel_physical_mapping_remove(lazy->pgmap->range.start,
                                  (lazy->pgmap->range.end + 1) - lazy->pgmap->range.start);
    mem_hotplug_done();
    untrack_pfn(NULL, lazy->start_pfn,
                (lazy->pgmap->range.end + 1) - lazy->pgmap->range.start, true);
    pgmap_array_delete(&lazy->pgmap->range);
    percpu_ref_exit(&lazy->pgmap->ref);
    lazy->pgmap->flags &= ~0x2;
    devmap_managed_enable_put(lazy->pgmap);
    xa_destroy(&lazy->active);
    kfree(lazy->ready);
    kfree(lazy);
}

/* ---------- 查询/校验/释放路径 ---------- */

struct dev_pagemap *get_dev_pagemap(unsigned long pfn, struct dev_pagemap *pgmap)
/* 0xffff87ff81360700 */
{
    unsigned long phys = pfn << 12;
    if (pgmap) {
        if (phys >= pgmap->range.start && phys <= pgmap->range.end) {
            if (!(pgmap->flags & PGMAP_FL_LAZY)) return pgmap;
            if (lazy_pfn_live(pgmap, pfn)) return pgmap;
        }
        put_dev_pagemap(pgmap);
    }
    rcu_read_lock();
    pgmap = xa_load(&pgmap_array, pfn);
    if (pgmap) {
        if ((pgmap->flags & PGMAP_FL_LAZY) && !lazy_pfn_live(pgmap, pfn)) pgmap = NULL;
        else if (!percpu_ref_tryget_live(&pgmap->ref)) pgmap = NULL;
    }
    rcu_read_unlock();
    return pgmap;
}

/* lazy_pfn_live: pfn>>52==0, pfn>>15<0x80000, mem_section[pfn>>22] 存在且对应
 * section flags bit1(SECTION_MARKED_PRESENT) 置位；若 flags bit3(SECTION_IS_EARLY)
 * 则视为有效，否则要求 usage=[section+8] 非空且 subsection bitmap 的第 (pfn>>9)&0x3f 位置位。
 * 该检查同时出现在 get_dev_pagemap 快/慢路径与 pgmap_pfn_valid。 */

bool pgmap_pfn_valid(struct dev_pagemap *pgmap, unsigned long pfn)
/* 0xffff87ff813609d0 */
{
    if (pgmap->flags & PGMAP_FL_LAZY) {
        /* 上述 mem_section/section flags/subsection map 校验；失败返回 false */
        if (!lazy_pfn_live_noarg(pfn)) return false;
    }
    /* 遍历 pgmap->nr_range 个 ranges: 命中对应 range/pfn；
     * 对 range_id==0 且 (flags&1) 且 pgmap 非空的情况，把 altmap reserve+free 加到 pfn_first */
    return pfn >= pfn_first;
}

/* pgmap_array_insert/delete/has_entry (0x360980/0x360930/0x360960) 对全局
 * xarray pgmap_array(0xffff87ff83605ca0) 按 pfn 区间插入/清除/查询；delete 末尾 synchronize_rcu。 */

void free_zone_device_page(struct page *page)
/* 0xffff87ff81360af0 */
{
    struct dev_pagemap *pgmap = page->pgmap; /* page+8 */
    if (WARN_ON_ONCE(!pgmap->ops || !pgmap->ops->page_free)) return;
    __mem_cgroup_uncharge(page_folio(page));
    page = compound_head(page);
    page->mapping = NULL;
    pgmap->ops->page_free(page);
    if (pgmap->type == MEMORY_DEVICE_PRIVATE || pgmap->type == MEMORY_DEVICE_COHERENT)
        put_dev_pagemap(pgmap);
    else
        set_page_count(page, 1);
}

/* ---------- pmem/DAX 集成 ---------- */

/* pmem_attach_disk (0xffff87ff81874730) 关键片段：
 *   ... alloc_dax(pmem,&pmem_dax_ops) ...
 *   if (nd_region->flags & 0x20 /* ND_REGION_LAZY_PAGEMAP, 由 virtio_pmem_probe 设置 */) {
 *       lazy = dev_pagemap_create_lazy(&pmem->pgmap, dev->numa_node, &pmem->virt_addr);
 *       if (IS_ERR(lazy)) error;
 *       ret = devm_add_action_or_reset(dev, pmem_lazy_release, lazy, "pmem_lazy_release");
 *       if (ret) { dev_pagemap_release_lazy(lazy); error; }
 *       pmem->lazy = lazy;
 *   } else {
 *       devm_memremap_pages(dev, &pmem->pgmap); // 普通 eager 路径
 *   }
 *   device_add_disk(...);
 *   if (pmem->lazy) { ret = dev_pagemap_add_lazy_stats(pmem->lazy, disk_name);
 *       if (ret) dev_warn(dev, "failed to create lazy pagemap stats: %d\n", ret); }
 *   devm_add_action_or_reset(dev, pmem_release_disk, pmem, "pmem_release_disk");
 */

void pmem_lazy_release(void *data)
/* 0xffff87ff81873dc0: NOP; jmp dev_pagemap_release_lazy */
{ dev_pagemap_release_lazy(data); }

int __pmem_clear_poison(struct pmem_device *pmem, loff_t offset, size_t len)
/* 0xffff87ff81873cf0, body 0x873cf6 */
{
    int cleared;
    if (pmem->lazy) {
        unsigned long pfn = (pmem->phys_addr + offset) >> 12;
        unsigned long nr = ((pmem->phys_addr + offset + len + 0xfff) >> 12) - pfn;
        int ret = dev_pagemap_ensure_lazy(pmem->lazy, pfn, nr);
        if (ret) return ret;
    }
    cleared = nvdimm_clear_poison(pmem->bb.dev, pmem->phys_addr + offset, len);
    if (cleared > 0) {
        (void)is_vmalloc_addr(pmem->virt_addr);
        arch_invalidate_pmem(pmem->virt_addr + offset, len);
    }
    return cleared;
}

long pmem_dax_direct_access(struct dax_device *dax_dev, pgoff_t pgoff,
                            long nr_pages, enum dax_access_mode mode,
                            void **kaddr, pfn_t *pfn)
/* 0xffff87ff81874f80 */
{
    struct pmem_device *pmem = dax_get_private(dax_dev);
    long len = __pmem_direct_access(pmem, pgoff, nr_pages, mode, kaddr, pfn);
    if (len > 0 && pfn && pmem->lazy) {
        long nr = min_t(long, len, nr_pages);
        int ret = dev_pagemap_ensure_lazy(pmem->lazy, pfn_to_pfn_t(*pfn) & 0xfffffffffffff, nr);
        if (ret) return ret;
    }
    return len;
}

int pmem_pagemap_memory_failure(struct dev_pagemap *pgmap, unsigned long pfn,
                                long nr_pages, int mf_flags)
/* 0xffff87ff81873d90; pgmap = &pmem->pgmap(0x88) */
{
    struct pmem_device *pmem = container_of(pgmap, struct pmem_device, pgmap);
    struct dax_device *dax_dev = pmem->dax_dev;
    int ret; unsigned long flags;
    flags = __srcu_read_lock(&dax_srcu_0x2c56750);
    if (!(dax_dev->holder_ops ... bit) ) ret = -EFAULT;
    else if (!dax_dev->holder_ops) ret = -ENOSYS;
    else ret = dax_holder_notify_failure(dax_dev,
             pfn * 0x1000 - pmem->data_offset - pmem->phys_addr,
             nr_pages << 12, mf_flags);
    __srcu_read_unlock(&dax_srcu_0x2c56750, flags);
    return ret;
}

ssize_t pmem_recovery_write(struct dax_device *dax_dev, pgoff_t pgoff,
                            void *addr, size_t bytes, struct iov_iter *iter)
/* 0xffff87ff81873fc0 */
{
    struct pmem_device *pmem = dax_get_private(dax_dev);
    if (!pmem->bb_badblocks /* pmem+0x40 */) {
        /* 直接 _copy_from_iter_flushcache(addr, bytes, iter) */
    } else {
        if (((uintptr_t)addr | bytes) & 0xfff) return 0;
        if (badblocks_check(...) == 0) { /* 直接 copy 路径 */ }
        else {
            cleared = __pmem_clear_poison(pmem, pgoff*4096 + pmem->data_offset, bytes);
            if (cleared < 0 || (cleared > 0 && cleared < bytes)) return 0;
            badblocks_clear(...); if (pmem->bb_dev) kernfs_notify(...);
            /* 再 _copy_from_iter_flushcache */
        }
    }
}

/* ---------- 普通 devm_memremap_pages 路径（对照） ---------- */
uint64_t devm_memremap_pages(struct device *dev, struct dev_pagemap *pgmap)
/* 0xffff87ff81360600 */
{
    void *ret = memremap_pages(pgmap, dev->numa_node);
    if (!IS_ERR(ret)) {
        int e = (int)__devm_add_action(dev, devm_memremap_pages_release, pgmap,
                                  "devm_memremap_pages_release");
        if (e) { memunmap_pages(pgmap); ret = ERR_PTR(e); }
    }
    return (uint64_t)ret;
}
