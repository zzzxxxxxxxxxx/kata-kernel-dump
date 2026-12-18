### pmem_pagemap_memory_failure @ 0xffff87ff81873d90

undefined4 pmem_pagemap_memory_failure(void *pgmap, long pfn, long nr_pages, int mf_flags)
{
    int64_t iVar1;
    int64_t iVar2;
    int64_t iVar3;
    code *pcVar4;
    uint32_t uVar5;
    undefined4 uVar6;
    
    iVar1 = *(int64_t *)((int64_t)pgmap + -0x80);
    iVar2 = *(int64_t *)((int64_t)pgmap + -0x88);
    iVar3 = *(int64_t *)((int64_t)pgmap + -0x10);
    uVar5 = sym.__srcu_read_lock(0xffff87ff82c56750);
    if ((*(uint64_t *)(iVar3 + 0x2d8) & 1) == 0) {
        uVar6 = 0xfffffffa;
    } else if (*(undefined8 **)(iVar3 + 0x2f0) == (undefined8 *)0x0) {
        uVar6 = 0xffffffa1;
    } else {
        uVar6 = (*(code *)**(undefined8 **)(iVar3 + 0x2f0))
                          (iVar3, (pfn * 0x1000 - iVar1) - iVar2, nr_pages << 0xc, mf_flags);
    }
    if (uVar5 < 2) {
        sym.__srcu_read_unlock(0xffff87ff82c56750, uVar5);
        return uVar6;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}
