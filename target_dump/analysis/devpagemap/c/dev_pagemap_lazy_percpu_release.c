### dev_pagemap_lazy_percpu_release @ 0xffff87ff81360c20

void dev_pagemap_lazy_percpu_release(void *ref)
{
    int32_t iVar1;
    int64_t *piVar2;
    int64_t iVar3;
    int64_t *piVar4;
    char cVar5;
    uint64_t uVar6;
    
    uVar6 = sym._raw_spin_lock_irqsave((int64_t)ref + 0x18);
    iVar1 = *(int32_t *)((int64_t)ref + 0x10);
    if (iVar1 != -1) {
        *(int32_t *)((int64_t)ref + 0x10) = iVar1 + 1;
    }
    if (*(int64_t *)((int64_t)ref + 0x20) != (int64_t)ref + 0x20) {
        piVar2 = *(int64_t **)((int64_t)ref + 0x20);
        func_0xffff87ff8111d370(piVar2[-1], 3, 0);
        cVar5 = sym.__list_del_entry_valid_or_report(piVar2);
        if (cVar5 != '\0') {
            iVar3 = *piVar2;
            piVar4 = (int64_t *)piVar2[1];
            *(int64_t **)(iVar3 + 8) = piVar4;
            *piVar4 = iVar3;
        }
        *piVar2 = (int64_t)piVar2;
        piVar2[1] = (int64_t)piVar2;
    }
    func_0xffff87ff81d12a00((int64_t)ref + 0x18);
    if ((uVar6 & 0x200) != 0) {
        func_0xffff87ff81d00af0();
    }
    return;
}
