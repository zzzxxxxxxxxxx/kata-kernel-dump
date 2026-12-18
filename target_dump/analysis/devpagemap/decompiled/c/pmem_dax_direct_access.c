### pmem_dax_direct_access @ 0xffff87ff81874f80

int64_t pmem_dax_direct_access(void *dax_dev, long pgoff, long nr_pages, int mode, void *kaddr, void *pfn)
{
    int32_t iVar1;
    int64_t iVar2;
    int64_t iVar3;
    
    iVar2 = sym.dax_get_private();
    iVar3 = sym.__pmem_direct_access(iVar2, pgoff, nr_pages, mode, kaddr, pfn);
    if (((0 < iVar3) && (pfn != (void *)0x0)) && (*(int64_t *)(iVar2 + 0x120) != 0)) {
        if (iVar3 < nr_pages) {
            nr_pages = iVar3;
        }
        iVar1 = sym.dev_pagemap_ensure_lazy(*(int64_t *)(iVar2 + 0x120), *(uint64_t *)pfn & 0xfffffffffffff, nr_pages);
        if (iVar1 != 0) {
            iVar3 = (int64_t)iVar1;
        }
    }
    return iVar3;
}
