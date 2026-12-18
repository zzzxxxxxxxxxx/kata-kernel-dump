### dev_pagemap_lazy_stat_show @ 0xffff87ff81360c30

int64_t dev_pagemap_lazy_stat_show(void *kobj, void *attr, char *buf)
{
    uint32_t uVar1;
    int64_t iVar2;
    int32_t iVar3;
    
    uVar1 = *(uint32_t *)((int64_t)attr + 0x20);
    iVar2 = *(int64_t *)((int64_t)kobj + 0x40);
    if (uVar1 == 2) {
        iVar3 = sym.sysfs_emit(buf, 0xffff87ff82286ed5, *(int64_t *)(iVar2 + 0x58) << 0xf);
        return (int64_t)iVar3;
    }
    if (uVar1 < 3) {
        if (uVar1 != 0) {
            iVar3 = sym.sysfs_emit(buf, 0xffff87ff82286ed5, *(undefined8 *)(iVar2 + 0x58));
            return (int64_t)iVar3;
        }
        iVar3 = sym.sysfs_emit(buf, 0xffff87ff82286ed5, *(undefined8 *)(iVar2 + 0x18));
        return (int64_t)iVar3;
    }
    if (uVar1 == 3) {
        iVar3 = sym.sysfs_emit(buf, 0xffff87ff82286ed5, *(undefined8 *)(iVar2 + 0x60));
        return (int64_t)iVar3;
    }
    iVar3 = sym.sysfs_emit(buf, 0xffff87ff82286ed5, 0);
    return (int64_t)iVar3;
}
