### dev_pagemap_create_lazy @ 0xffff87ff81360d80

// WARNING: [rz-ghidra] Detected overlap for variable var_68h

undefined8 * *dev_pagemap_create_lazy(void *pgmap, int nid, void *kaddr)
{
    int64_t iVar1;
    uint64_t uVar2;
    char cVar3;
    int32_t iVar4;
    undefined8 *puVar5;
    int64_t iVar6;
    uint64_t uVar7;
    uint8_t *puVar8;
    undefined8 *puVar9;
    uint64_t uVar10;
    uint64_t uVar11;
    int64_t in_GS_OFFSET;
    int64_t var_6ch;
    int64_t var_60h;
    int64_t var_58h;
    int64_t var_50h;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    uVar11 = *(uint64_t *)((int64_t)pgmap + 0x88) >> 0xc;
    uVar10 = (*(uint64_t *)((int64_t)pgmap + 0x90) >> 0xc) + 1;
    var_38h = *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490);
    puVar5 = (undefined8 *)0xffffffffffffffea;
    if ((uVar10 <= uVar11) || (((uVar10 - uVar11 | uVar11) & 0x1ff) != 0)) goto code_r0xffff87ff81360de0;
    puVar5 = (undefined8 *)sym.kmalloc_trace(*(undefined8 *)0xffff87ff8234fbd8, 0xdc0, 0x78);
    if (puVar5 == (undefined8 *)0x0) goto code_r0xffff87ff81361164;
    *puVar5 = pgmap;
    puVar5[1] = uVar11;
    puVar5[2] = uVar10;
    puVar5[3] = uVar10 - uVar11 >> 9;
    *(int *)((int64_t)puVar5 + 0x74) = nid;
    sym.__mutex_init(puVar5 + 7, 0xffff87ff821f5685, 0xffff87ff83605cb0);
    puVar5[5] = 0;
    puVar5[6] = 0;
    iVar6 = sym.__kmalloc((puVar5[3] + 0x3f >> 6) << 3, 0xdc0);
    puVar5[4] = iVar6;
    if (iVar6 == 0) {
        puVar9 = (undefined8 *)0xfffffffffffffff4;
    } else {
        var_50h = 0;
        var_48h = 0;
        var_40h = 0;
        var_48h = sym.cc_mkdec((_obj.sme_me_mask | 0x8000000000000163) & _obj.__default_kernel_pte_mask);
        var_40h = (int64_t)pgmap;
        if (((((*(int32_t *)((int64_t)pgmap + 0x60) == 3) && (*(int32_t *)((int64_t)pgmap + 0x80) == 1)) &&
             (*(int64_t *)((int64_t)pgmap + 0x68) == 0)) &&
            (((*(uint8_t *)((int64_t)pgmap + 100) & 1) == 0 || (pgmap == (void *)0x0)))) &&
           ((uVar10 = *(uint64_t *)((int64_t)pgmap + 0x88), (uVar10 & 0x1fffff) == 0 &&
            (uVar11 = (*(int64_t *)((int64_t)pgmap + 0x90) + 1) - uVar10, (uVar11 & 0x1fffff) == 0)))) {
            iVar4 = sym.region_intersects(uVar10, uVar11, 0x200, 0);
            if (iVar4 == 1) {
                *(undefined4 *)((int64_t)pgmap + 0x40) = 0;
                uVar10 = *(uint64_t *)((int64_t)pgmap + 0x88);
                iVar6 = (int64_t)pgmap + 0x30;
                uVar11 = *(uint64_t *)((int64_t)pgmap + 0x90);
                sym.__init_swait_queue_head((int64_t)pgmap + 0x48, 0xffff87ff821c015a, 0xffff87ff83605cb0);
                iVar4 = sym.percpu_ref_init(iVar6, sym.dev_pagemap_lazy_percpu_release, 0, 0xcc0);
                if (iVar4 == 0) {
                    *(uint32_t *)((int64_t)pgmap + 100) = *(uint32_t *)((int64_t)pgmap + 100) | 2;
                    uVar7 = uVar10 >> 0xc;
                    sym.devmap_managed_enable_get(pgmap);
                    cVar3 = sym.pgmap_array_has_entry(uVar7);
                    if ((cVar3 == '\0') && (cVar3 = sym.pgmap_array_has_entry(uVar11 >> 0xc), cVar3 == '\0')) {
                        iVar4 = sym.pgmap_array_insert((int64_t)pgmap + 0x88, pgmap);
                        if (iVar4 == 0) {
                            iVar4 = sym.track_pfn_remap(0, &var_48h, uVar7, 0, 
                                                        (*(int64_t *)((int64_t)pgmap + 0x90) + 1) -
                                                        *(int64_t *)((int64_t)pgmap + 0x88));
                            if (iVar4 == 0) {
                                iVar4 = -0x16;
                                cVar3 = sym.mhp_range_allowed
                                                  (*(int64_t *)((int64_t)pgmap + 0x88), 
                                                   (*(int64_t *)((int64_t)pgmap + 0x90) + 1) -
                                                   *(int64_t *)((int64_t)pgmap + 0x88), 1);
                                if (cVar3 != '\0') {
                                    sym.mem_hotplug_begin();
                                    uVar11 = uVar11 >> 0x1b;
                                    for (uVar10 = uVar10 >> 0x1b; uVar10 <= uVar11; uVar10 = uVar10 + 1) {
                                        uVar2 = _obj.mem_section;
                                        if (uVar10 < 0x80000) {
                                            while ((uVar2 != 0 &&
                                                   (iVar1 = *(int64_t *)(_obj.mem_section + (uVar10 >> 7) * 8),
                                                   iVar1 != 0))) {
                                                puVar8 = (uint8_t *)(iVar1 + (uint64_t)((uint32_t)uVar10 & 0x7f) * 0x20)
                                                ;
                                                if ((puVar8 != (uint8_t *)0x0) && ((*puVar8 & 8) != 0)) {
                                                    iVar4 = -0x16;
                                                    goto code_r0xffff87ff813610f7;
                                                }
                                                uVar10 = uVar10 + 1;
                                                uVar2 = uVar10;
                                                if (uVar11 < uVar10) goto code_r0xffff87ff813611a2;
                                            }
                                        }
                                    }
code_r0xffff87ff813611a2:
                                    iVar4 = sym.vendor_81072690(nid, *(int64_t *)((int64_t)pgmap + 0x88), 
                                                                (*(int64_t *)((int64_t)pgmap + 0x90) + 1) -
                                                                *(int64_t *)((int64_t)pgmap + 0x88), &var_50h);
                                    if (iVar4 == 0) {
                                        sym.mem_hotplug_done();
                                        puVar9 = (undefined8 *)
                                                 (_obj.page_offset_base + *(int64_t *)((int64_t)pgmap + 0x88));
                                        goto code_r0xffff87ff81360fb3;
                                    }
code_r0xffff87ff813610f7:
                                    sym.mem_hotplug_done();
                                }
                                sym.untrack_pfn(0, uVar7, 
                                                (*(int64_t *)((int64_t)pgmap + 0x90) + 1) -
                                                *(int64_t *)((int64_t)pgmap + 0x88), 1);
                            }
                            sym.pgmap_array_delete((int64_t)pgmap + 0x88);
                        }
                    } else {
                        iVar4 = -0xc;
                    }
                    sym.percpu_ref_kill_and_confirm(iVar6, 0);
                    sym.wait_for_completion((int64_t)pgmap + 0x40);
                    sym.percpu_ref_exit(iVar6);
                    *(uint32_t *)((int64_t)pgmap + 100) = *(uint32_t *)((int64_t)pgmap + 100) & 0xfffffffd;
                    puVar9 = (undefined8 *)(int64_t)iVar4;
                    sym.devmap_managed_enable_put(pgmap);
                } else {
                    puVar9 = (undefined8 *)(int64_t)iVar4;
                }
code_r0xffff87ff81360fb3:
                if (puVar9 < (undefined8 *)0xfffffffffffff001) {
                    if (kaddr != (void *)0x0) {
                        *(undefined8 **)kaddr = puVar9;
                    }
                    goto code_r0xffff87ff81360de0;
                }
            } else {
                puVar9 = (undefined8 *)0xfffffffffffffffa;
            }
        } else {
            puVar9 = (undefined8 *)0xffffffffffffffea;
        }
        sym.kfree(puVar5[4]);
    }
    sym.xa_destroy(puVar5 + 5);
    sym.kfree(puVar5);
    puVar5 = puVar9;
code_r0xffff87ff81360de0:
    while (var_38h != *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
        sym.__stack_chk_fail();
code_r0xffff87ff81361164:
        puVar5 = (undefined8 *)0xfffffffffffffff4;
    }
    return puVar5;
}
