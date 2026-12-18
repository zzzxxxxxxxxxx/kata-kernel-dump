### dev_pagemap_add_lazy_stats @ 0xffff87ff81360cc0

// WARNING: Variable defined which should be unmapped: var_1ch

uint64_t dev_pagemap_add_lazy_stats(void *lazy, char *name)
{
    int64_t iVar1;
    uint64_t uVar2;
    undefined4 uStack_20;
    int64_t var_1ch;
    
    if (lazy == (void *)0x0) {
        return 0xffffffea;
    }
    if (*(int64_t *)0xffff87ff83605cb0 != 0) {
        if ((name == (char *)0x0) || (*name == '\0')) {
            uVar2 = 0xffffffed;
        } else {
            iVar1 = sym.kmalloc_trace(*(undefined8 *)0xffff87ff8234fba8, 0xdc0, 0x48);
            if (iVar1 == 0) {
                uVar2 = 0xfffffff4;
            } else {
                *(void **)(iVar1 + 0x40) = lazy;
                uVar2 = sym.kobject_init_and_add(CONCAT44((undefined4)var_1ch, uStack_20));
                if ((int32_t)uVar2 != 0) {
                    sym.kobject_put(iVar1);
                    return uVar2 & 0xffffffff;
                }
                *(int64_t *)((int64_t)lazy + 0x68) = iVar1;
            }
        }
        return uVar2;
    }
    return 0xffffffed;
}
