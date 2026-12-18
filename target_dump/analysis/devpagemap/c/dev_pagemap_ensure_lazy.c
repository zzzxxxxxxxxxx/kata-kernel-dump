### dev_pagemap_ensure_lazy @ 0xffff87ff813611f0

// WARNING: [rz-ghidra] Detected overlap for variable var_5ch

int32_t dev_pagemap_ensure_lazy(void *lazy, long start_pfn, long nr_pages)
{
    int64_t iVar1;
    int64_t iVar2;
    uint32_t *puVar3;
    int64_t iVar4;
    int64_t iVar5;
    undefined8 uVar6;
    code *pcVar7;
    int32_t iVar8;
    int64_t iVar9;
    uint64_t uVar10;
    int64_t *piVar11;
    uint64_t uVar12;
    uint64_t uVar13;
    uint64_t *puVar14;
    uint64_t uVar15;
    uint32_t uVar16;
    int64_t iVar17;
    int64_t in_GS_OFFSET;
    int64_t var_68h;
    int64_t var_58h;
    int64_t var_50h;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    if (lazy == (void *)0x0) {
        iVar8 = -0x16;
    } else {
        if (nr_pages != 0) {
            uVar12 = *(uint64_t *)((int64_t)lazy + 8);
            if ((((uint64_t)start_pfn < uVar12) || (CARRY8(nr_pages, start_pfn))) ||
               (*(uint64_t *)((int64_t)lazy + 0x10) < (uint64_t)(nr_pages + start_pfn))) {
                iVar8 = -0x22;
            } else {
                uVar13 = start_pfn - uVar12 >> 9;
                uVar12 = ((nr_pages + start_pfn) - 1U) - uVar12 >> 9;
                iVar5 = *(int64_t *)(in_GS_OFFSET + -0x77fffffce080);
                if (uVar13 <= uVar12) {
                    do {
                        iVar4 = (uVar13 >> 6) * 8;
                        uVar15 = 1L << ((uint8_t)uVar13 & 0x3f);
                        if ((*(uint64_t *)(*(int64_t *)((int64_t)lazy + 0x20) + iVar4) & uVar15) == 0) {
                            iVar1 = (int64_t)lazy + 0x38;
                            sym.mutex_lock(iVar1);
                            if ((uVar15 & *(uint64_t *)(*(int64_t *)((int64_t)lazy + 0x20) + iVar4)) == 0) {
                                if (*(char *)((int64_t)lazy + 0x70) != '\0') {
                                    sym.mutex_unlock(iVar1);
                                    return -6;
                                }
                                iVar2 = (int64_t)lazy + 0x28;
                                iVar9 = sym.xa_load(iVar2, uVar13);
                                if (iVar9 != 0) {
    // WARNING: Does not return
                                    pcVar7 = (code *)invalidInstructionException();
                                    (*pcVar7)();
                                }
                                iVar9 = *(int64_t *)((int64_t)lazy + 8);
                                uVar16 = *(uint32_t *)(iVar5 + 0x2c);
                                puVar3 = (uint32_t *)(iVar5 + 0x2c);
                                *puVar3 = *puVar3 | 0x80000;
                                uVar16 = uVar16 & 0x80000;
                                sym._raw_spin_lock(iVar2);
                                uVar10 = sym.__xa_cmpxchg(iVar2, uVar13, 0, 0x406, 0xcc0);
                                func_0xffff87ff81d12a00(iVar2);
                                if ((((uint32_t)uVar10 & 3) == 2) && (0xffffffffffffc005 < uVar10)) {
                                    iVar8 = (int32_t)((int64_t)uVar10 >> 2);
                                    goto code_r0xffff87ff81361424;
                                }
                                piVar11 = (int64_t *)
                                          sym.kmalloc_trace(*(undefined8 *)0xffff87ff8234fbb8, 0xdc0, 0x80008);
                                if (piVar11 == (int64_t *)0x0) {
                                    iVar8 = -0xc;
                                } else {
                                    iVar9 = iVar9 + uVar13 * 0x200;
                                    *piVar11 = iVar9;
                                    sym.mem_hotplug_begin();
                                    uVar6 = *(undefined8 *)lazy;
                                    iVar8 = *(int32_t *)((int64_t)lazy + 0x74);
                                    if (iVar8 < 0) {
                                        iVar8 = *(int32_t *)(in_GS_OFFSET + -0x77fffffd0440);
                                    }
                                    iVar17 = *(int64_t *)((int64_t)iVar8 * 8 + -0x78007d48d020);
                                    iVar8 = sym.vendor_813357f0(iVar8, iVar9, uVar6);
                                    if (iVar8 == 0) {
                                        iVar17 = iVar17 + 0x1800;
                                        sym.move_pfn_range_to_zone(iVar17, iVar9, 0x200, 0, 1);
                                        sym.memmap_init_zone_device(iVar17, iVar9, 0x200, uVar6);
                                        uVar10 = sym.xa_store(iVar2, uVar13, piVar11, 0x800);
                                        if ((((uint32_t)uVar10 & 3) == 2) && (0xffffffffffffc005 < uVar10)) {
    // WARNING: Does not return
                                            pcVar7 = (code *)invalidInstructionException();
                                            (*pcVar7)();
                                        }
                                        uVar10 = *(uint64_t *)(*(int64_t *)lazy + 0x30);
                                        if ((uVar10 & 3) == 0) {
                                            piVar11 = (int64_t *)(in_GS_OFFSET + uVar10);
                                            *piVar11 = *piVar11 + 0x200;
                                        } else {
                                            piVar11 = *(int64_t **)(*(int64_t *)lazy + 0x38);
                                            LOCK();
                                            *piVar11 = *piVar11 + 0x200;
                                            UNLOCK();
                                        }
                                        sym.vendor_81335ac0(iVar9, 1);
                                        sym.mem_hotplug_done();
                                        *(uint32_t *)(*(int64_t *)(in_GS_OFFSET + -0x77fffffce080) + 0x2c) =
                                             *(uint32_t *)(*(int64_t *)(in_GS_OFFSET + -0x77fffffce080) + 0x2c) &
                                             0xfff7ffff | uVar16;
                                        puVar14 = (uint64_t *)(iVar4 + *(int64_t *)((int64_t)lazy + 0x20));
                                        *puVar14 = uVar15 | *puVar14;
                                        LOCK();
                                        *(int64_t *)((int64_t)lazy + 0x58) = *(int64_t *)((int64_t)lazy + 0x58) + 1;
                                        UNLOCK();
                                        sym.mutex_unlock(iVar1);
                                        goto joined_r0xffff87ff81361463;
                                    }
                                    sym.mem_hotplug_done();
                                    sym.kfree(piVar11);
                                }
                                sym._raw_spin_lock(iVar2);
                                sym.__xa_cmpxchg(iVar2, uVar13, 0x406, 0, 0);
                                func_0xffff87ff81d12a00(iVar2);
code_r0xffff87ff81361424:
                                *(uint32_t *)(*(int64_t *)(in_GS_OFFSET + -0x77fffffce080) + 0x2c) =
                                     *(uint32_t *)(*(int64_t *)(in_GS_OFFSET + -0x77fffffce080) + 0x2c) & 0xfff7ffff |
                                     uVar16;
                                LOCK();
                                *(int64_t *)((int64_t)lazy + 0x60) = *(int64_t *)((int64_t)lazy + 0x60) + 1;
                                UNLOCK();
                                sym.mutex_unlock(iVar1);
                                return iVar8;
                            }
                            sym.mutex_unlock(iVar1);
                        }
joined_r0xffff87ff81361463:
                        if (uVar12 == uVar13) break;
                        uVar13 = uVar13 + 1;
                    } while( true );
                }
                iVar8 = 0;
            }
            return iVar8;
        }
        iVar8 = -0x22;
    }
    return iVar8;
}
