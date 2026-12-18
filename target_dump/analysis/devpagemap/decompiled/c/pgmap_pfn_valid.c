### pgmap_pfn_valid @ 0xffff87ff813609d0

undefined8 pgmap_pfn_valid(void *pgmap, long pfn)
{
    int64_t iVar1;
    uint64_t uVar2;
    uint64_t *puVar3;
    int32_t iVar4;
    
    if ((*(uint8_t *)((int64_t)pgmap + 100) & 2) != 0) {
        if ((uint64_t)pfn >> 0x34 != 0) {
            return 0;
        }
        if (0x7ffff < (uint64_t)pfn >> 0xf) {
            return 0;
        }
        if (_obj.mem_section == 0) {
            return 0;
        }
        iVar1 = *(int64_t *)(_obj.mem_section + ((uint64_t)pfn >> 0x16) * 8);
        if (iVar1 == 0) {
            return 0;
        }
        puVar3 = (uint64_t *)((uint64_t)((uint32_t)((uint64_t)pfn >> 0xf) & 0x7f) * 0x20 + iVar1);
        if (puVar3 == (uint64_t *)0x0) {
            return 0;
        }
        if ((*puVar3 & 2) == 0) {
            return 0;
        }
        if ((*puVar3 & 8) == 0) {
            if (puVar3[1] == 0) {
                return 0;
            }
            if ((*(uint64_t *)(puVar3[1] + 0x10) >> ((uint32_t)((uint64_t)pfn >> 9) & 0x3f) & 1) == 0) {
                return 0;
            }
        }
    }
    if (*(int32_t *)((int64_t)pgmap + 0x80) < 1) {
        return 0;
    }
    puVar3 = (uint64_t *)((int64_t)pgmap + 0x88);
    iVar4 = 0;
    while ((uVar2 = *puVar3 >> 0xc, (uint64_t)pfn < uVar2 || (puVar3[1] >> 0xc < (uint64_t)pfn))) {
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 2;
        if (iVar4 == *(int32_t *)((int64_t)pgmap + 0x80)) {
            return 0;
        }
    }
    if (((iVar4 == 0) && ((*(uint8_t *)((int64_t)pgmap + 100) & 1) != 0)) && (pgmap != (void *)0x0)) {
        uVar2 = uVar2 + *(int64_t *)((int64_t)pgmap + 0x18) + *(int64_t *)((int64_t)pgmap + 0x10);
    }
    return CONCAT71((unkint7)(uVar2 >> 8), uVar2 <= (uint64_t)pfn);
}
