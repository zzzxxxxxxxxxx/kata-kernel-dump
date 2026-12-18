### get_dev_pagemap @ 0xffff87ff81360700

void * *get_dev_pagemap(long pfn, void *pgmap)
{
    int64_t *piVar1;
    void *pvVar2;
    int64_t iVar3;
    int64_t iVar4;
    uint64_t *puVar5;
    int64_t in_GS_OFFSET;
    bool bVar6;
    
    if (pgmap != (void *)0x0) {
        if ((*(uint64_t *)((int64_t)pgmap + 0x88) <= (uint64_t)(pfn << 0xc)) &&
           ((uint64_t)(pfn << 0xc) <= *(uint64_t *)((int64_t)pgmap + 0x90))) {
            if ((*(uint8_t *)((int64_t)pgmap + 100) & 2) == 0) {
                return pgmap;
            }
            if ((((((uint64_t)pfn >> 0x34 == 0) && ((uint64_t)pfn >> 0xf < 0x80000)) && (_obj.mem_section != 0)) &&
                ((iVar3 = *(int64_t *)(_obj.mem_section + ((uint64_t)pfn >> 0x16) * 8), iVar3 != 0 &&
                 (puVar5 = (uint64_t *)((uint64_t)((uint32_t)((uint64_t)pfn >> 0xf) & 0x7f) * 0x20 + iVar3),
                 puVar5 != (uint64_t *)0x0)))) && ((*puVar5 & 2) != 0)) {
                if ((*puVar5 & 8) != 0) {
                    return pgmap;
                }
                if ((puVar5[1] != 0) &&
                   ((*(uint64_t *)(puVar5[1] + 0x10) >> ((uint32_t)((uint64_t)pfn >> 9) & 0x3f) & 1) != 0)) {
                    return pgmap;
                }
            }
        }
        if ((*(uint64_t *)((int64_t)pgmap + 0x30) & 3) == 0) {
            piVar1 = (int64_t *)(in_GS_OFFSET + *(uint64_t *)((int64_t)pgmap + 0x30));
            *piVar1 = *piVar1 + -1;
        } else {
            piVar1 = *(int64_t **)((int64_t)pgmap + 0x38);
            LOCK();
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (*piVar1 == 0) {
                (**(code **)(*(int64_t *)((int64_t)pgmap + 0x38) + 8))((int64_t)pgmap + 0x30);
            }
        }
    }
    pvVar2 = (void *)sym.xa_load(0xffff87ff83605ca0, pfn & 0xfffffffffffff);
    if (pvVar2 != (void *)0x0) {
        if ((*(uint8_t *)((int64_t)pvVar2 + 100) & 2) != 0) {
            if (0xfffffffffffff < (uint64_t)pfn) {
                return (void *)0x0;
            }
            if (0x7ffff < (uint64_t)pfn >> 0xf) {
                return (void *)0x0;
            }
            if (_obj.mem_section == 0) {
                return (void *)0x0;
            }
            iVar3 = *(int64_t *)(_obj.mem_section + ((uint64_t)pfn >> 0x16) * 8);
            if (iVar3 == 0) {
                return (void *)0x0;
            }
            puVar5 = (uint64_t *)(iVar3 + (uint64_t)((uint32_t)((uint64_t)pfn >> 0xf) & 0x7f) * 0x20);
            if (puVar5 == (uint64_t *)0x0) {
                return (void *)0x0;
            }
            if ((*puVar5 & 2) == 0) {
                return (void *)0x0;
            }
            if ((*puVar5 & 8) == 0) {
                if (puVar5[1] == 0) {
                    return (void *)0x0;
                }
                if ((*(uint64_t *)(puVar5[1] + 0x10) >> ((uint32_t)((uint64_t)pfn >> 9) & 0x3f) & 1) == 0) {
                    return (void *)0x0;
                }
            }
        }
        if ((*(uint64_t *)((int64_t)pvVar2 + 0x30) & 3) == 0) {
            piVar1 = (int64_t *)(in_GS_OFFSET + *(uint64_t *)((int64_t)pvVar2 + 0x30));
            *piVar1 = *piVar1 + 1;
            return pvVar2;
        }
        if ((*(uint8_t *)((int64_t)pvVar2 + 0x30) & 2) == 0) {
            piVar1 = *(int64_t **)((int64_t)pvVar2 + 0x38);
            iVar3 = *piVar1;
            while (iVar3 != 0) {
                LOCK();
                iVar4 = *piVar1;
                bVar6 = iVar3 == iVar4;
                if (bVar6) {
                    *piVar1 = iVar3 + 1;
                    iVar4 = iVar3;
                }
                UNLOCK();
                iVar3 = iVar4;
                if (bVar6) {
                    return pvVar2;
                }
            }
        }
    }
    return (void *)0x0;
}
