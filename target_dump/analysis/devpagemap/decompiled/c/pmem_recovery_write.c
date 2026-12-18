### pmem_recovery_write @ 0xffff87ff81873fc0

// WARNING: Instruction at (ram,0xffff87ff8170deed) overlaps instruction at (ram,0xffff87ff8170deec)
// 
// WARNING: Control flow encountered bad instruction data
// WARNING: Possible PIC construction at 0xffff87ff81874311: Changing call to branch
// WARNING: Possible PIC construction at 0xffff87ff818740e3: Changing call to branch
// WARNING: Removing unreachable block (ram,0xffff87ff81874316)
// WARNING: Removing unreachable block (ram,0xffff87ff816c5c80)
// WARNING: Removing unreachable block (ram,0xffff87ff816c5c9f)
// WARNING: Removing unreachable block (ram,0xffff87ff816c5c90)
// WARNING: Removing unreachable block (ram,0xffff87ff818740e8)
// WARNING: Removing unreachable block (ram,0xffff87ff818740f5)
// WARNING: Removing unreachable block (ram,0xffff87ff81874119)
// WARNING: Variable defined which should be unmapped: var_30h
// WARNING: [rz-ghidra] Detected overlap for variable var_44h

uint64_t * pmem_recovery_write(void *dax_dev, long pgoff, void *addr, unsigned long bytes, void *iter)
{
    uint8_t *puVar1;
    uint8_t uVar2;
    int64_t iVar3;
    code *pcVar4;
    int32_t iVar5;
    int64_t iVar6;
    undefined8 uVar7;
    void *pvVar8;
    uint64_t uVar9;
    uint64_t *puVar10;
    uint64_t extraout_RDX;
    char cVar11;
    void *pvVar12;
    uint64_t *puVar13;
    uint64_t *puVar14;
    int64_t unaff_RBX;
    int64_t *piVar15;
    int64_t *piVar16;
    int64_t *piVar17;
    undefined8 *puVar18;
    unsigned long unaff_RBP;
    uint64_t *puVar19;
    uint64_t *puVar20;
    int64_t iVar21;
    char *pcVar22;
    undefined *puVar23;
    int64_t *piVar24;
    uint64_t *puVar25;
    void *unaff_R12;
    int32_t iVar26;
    uint32_t uVar27;
    uint64_t *unaff_R13;
    void *unaff_R14;
    void *pvVar28;
    uint64_t *unaff_R15;
    int64_t in_GS_OFFSET;
    undefined auVar29 [16];
    int64_t var_80h;
    undefined8 uStack_60;
    int64_t var_58h;
    int64_t var_50h;
    undefined var_44h [4];
    int64_t var_40h;
    int64_t var_38h;
    int64_t var_30h;
    
    piVar17 = &var_58h;
    var_38h = *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490);
    uStack_60 = 0xffff87ff81873ff4;
    puVar10 = (uint64_t *)bytes;
    puVar13 = (uint64_t *)pgoff;
    puVar23 = iter;
    var_30h = unaff_RBX;
    pvVar8 = (void *)sym.dax_get_private();
    puVar14 = (uint64_t *)pgoff;
    pvVar28 = unaff_R14;
    puVar25 = unaff_R15;
    if (*(int32_t *)((int64_t)pvVar8 + 0x40) == 0) {
code_r0xffff87ff81873ffb:
        pvVar12 = (void *)var_30h;
        pvVar8 = pvVar28;
        if (var_38h != *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
code_r0xffff87ff81874123:
            uStack_60 = 0xffff87ff81874128;
            sym.__stack_chk_fail();
            uVar9 = extraout_RDX;
            do {
                *(uint64_t **)((int64_t)piVar17 + -8) = puVar25;
                *(void **)((int64_t)piVar17 + -0x10) = pvVar8;
                pvVar8 = (void *)(uVar9 & 0xffffffff);
                *(uint64_t **)((int64_t)piVar17 + -0x18) = puVar14;
                *(void **)((int64_t)piVar17 + -0x20) = iter;
                *(unsigned long *)((int64_t)piVar17 + -0x28) = bytes;
                uVar27 = (uint32_t)puVar23;
                bytes = (uint64_t)puVar23 & 0xffffffff;
                *(void **)((int64_t)piVar17 + -0x30) = addr;
                iVar21 = *(int64_t *)((int64_t)dax_dev + 0x18);
                iVar6 = (int64_t)puVar10 * 0x200 + *(int64_t *)((int64_t)dax_dev + 8);
                *(undefined8 *)((int64_t)piVar17 + -0x38) = *(undefined8 *)(in_GS_OFFSET + -0x77fffffdf490);
                puVar14 = (uint64_t *)(iVar21 + iVar6);
                puVar19 = puVar13;
                if (*(int32_t *)((int64_t)dax_dev + 0x40) == 0) {
code_r0xffff87ff81874179:
                    puVar25 = *(uint64_t **)(in_GS_OFFSET + -0x77fffffce080);
                    dax_dev = addr;
                    puVar20 = puVar19;
                    while (uVar27 != 0) {
                        *(int32_t *)((int64_t)puVar25 + 0xafc) = *(int32_t *)((int64_t)puVar25 + 0xafc) + 1;
                        uVar27 = 0x1000 - (int32_t)pvVar8;
                        dax_dev = (void *)(uint64_t)uVar27;
                        if ((uint32_t)bytes < uVar27) {
                            dax_dev = (void *)bytes;
                        }
                        puVar20 = (uint64_t *)
                                  (((int64_t)puVar13 - _obj.vmemmap_base >> 6) * 0x1000 + _obj.page_offset_base +
                                  (int64_t)pvVar8);
                        *(void **)((int64_t)piVar17 + -0x50) = dax_dev;
                        *(undefined8 *)((int64_t)piVar17 + -0x58) = 0xffff87ff818741c7;
                        sym.__memcpy_flushcache(puVar14, puVar20, dax_dev);
                        *(int32_t *)((int64_t)puVar25 + 0xafc) = *(int32_t *)((int64_t)puVar25 + 0xafc) + -1;
                        puVar13 = puVar13 + 8;
                        pvVar8 = (void *)0x0;
                        puVar14 = (uint64_t *)((int64_t)puVar14 + *(int64_t *)((int64_t)piVar17 + -0x50));
                        uVar27 = (uint32_t)bytes - (int32_t)dax_dev;
                        bytes = (unsigned long)uVar27;
                    }
                    puVar10 = (uint64_t *)0x0;
                    iter = puVar13;
                } else {
                    puVar25 = (uint64_t *)((int64_t)dax_dev + 0x38);
                    *(int64_t *)((int64_t)piVar17 + -0x50) = iVar6;
                    *(undefined8 *)((int64_t)piVar17 + -0x58) = 0xffff87ff8187422b;
                    iVar5 = sym.badblocks_check(puVar25, puVar10, (uint64_t)puVar23 >> 9 & 0x7fffff, 
                                                (undefined *)((int64_t)piVar17 + -0x40), 
                                                (undefined *)((int64_t)piVar17 + -0x44));
                    puVar20 = *(uint64_t **)((int64_t)piVar17 + -0x50);
                    addr = dax_dev;
                    puVar19 = puVar10;
                    if (iVar5 == 0) goto code_r0xffff87ff81874179;
                    *(undefined8 *)((int64_t)piVar17 + -0x58) = 0xffff87ff81874244;
                    iVar6 = func_0xffff87ff81873cf0(dax_dev, puVar20, bytes);
                    iVar21 = *(int64_t *)((int64_t)piVar17 + -0x50);
                    if (-1 < iVar6) {
                        iVar3 = *(int64_t *)((int64_t)dax_dev + 8);
                        if (iVar6 >> 9 != 0) {
                            *(int64_t *)((int64_t)piVar17 + -0x50) = iVar6;
                            puVar20 = (uint64_t *)((uint64_t)(iVar21 - iVar3) >> 9);
                            *(undefined8 *)((int64_t)piVar17 + -0x58) = 0xffff87ff81874288;
                            sym.badblocks_clear(puVar25);
                            iVar6 = *(int64_t *)((int64_t)piVar17 + -0x50);
                            if (*(int64_t *)((int64_t)dax_dev + 0x30) != 0) {
                                *(undefined8 *)((int64_t)piVar17 + -0x58) = 0xffff87ff8187429a;
                                sym.kernfs_notify();
                                iVar6 = *(int64_t *)((int64_t)piVar17 + -0x50);
                            }
                        }
                        puVar19 = puVar20;
                        if ((int64_t)((uint64_t)puVar23 & 0xffffffff) <= iVar6) goto code_r0xffff87ff81874179;
                    }
                    puVar10 = (uint64_t *)0xa;
                    iter = puVar13;
                }
                if (*(int64_t *)((int64_t)piVar17 + -0x38) == *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
                    *(char *)((int64_t)dax_dev + 0x5d5b20c4U) =
                         *(char *)((int64_t)dax_dev + 0x5d5b20c4U) + (char)puVar10;
                    return puVar10;
                }
                *(undefined8 *)((int64_t)piVar17 + -0x58) = 0xffff87ff818742a5;
                sym.__stack_chk_fail();
                *(void **)((int64_t)piVar17 + -0x58) = dax_dev;
                addr = (void *)((int64_t)puVar20 << 0xc);
                *(undefined8 *)((int64_t)piVar17 + -0x60) = 0xffff87ff818742c3;
                dax_dev = (void *)sym.dax_get_private();
                puVar10 = (uint64_t *)(((uint64_t)puVar20 & 0xfffffffffffff) << 3);
                iVar21 = _obj.phys_base;
                if (0xffff87ff835b0fff < (uint64_t)((int64_t)obj.empty_zero_page - _obj.kernel_map_base)) {
                    iVar21 = _obj.kernel_map_base - _obj.page_offset_base;
                }
                puVar23 = (undefined *)0x1000;
                uVar9 = 0;
                puVar13 = (uint64_t *)
                          (((uint64_t)(iVar21 + ((int64_t)obj.empty_zero_page - _obj.kernel_map_base)) >> 0xc) * 0x40 +
                          _obj.vmemmap_base);
                puVar18 = (undefined8 *)((int64_t)piVar17 + -0x60);
                piVar17 = (int64_t *)((int64_t)piVar17 + -0x60);
                *puVar18 = 0xffff87ff81874316;
            } while( true );
        }
    } else {
        puVar14 = (uint64_t *)(pgoff * 0x1000);
        puVar10 = (uint64_t *)&var_40h;
        dax_dev = (void *)((int64_t)pvVar8 + 0x38);
        puVar13 = (uint64_t *)((pgoff & 0xfffffffffffffU) << 3);
        puVar23 = var_44h;
        uVar9 = bytes + 0xfff + (uint64_t)((uint32_t)addr & 0xfff);
        puVar25 = (uint64_t *)(uVar9 & 0xfffffffffffff000);
        var_58h = CONCAT44(var_58h._4_4_, (int32_t)puVar25);
        uStack_60 = 0xffff87ff81874074;
        var_50h = (int64_t)dax_dev;
        iVar5 = sym.badblocks_check(dax_dev, puVar13, (uVar9 & 0xfffff000) >> 9);
        pvVar28 = pvVar8;
        if (iVar5 == 0) goto code_r0xffff87ff81873ffb;
        if ((((uint64_t)addr | bytes) & 0xfff) != 0) {
code_r0xffff87ff81874085:
            addr = (void *)0x0;
            if (var_38h == *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
                return (uint64_t *)0x0;
            }
            goto code_r0xffff87ff81874123;
        }
        puVar14 = (uint64_t *)((int64_t)puVar14 + *(int64_t *)((int64_t)pvVar8 + 8));
        uStack_60 = 0xffff87ff818740be;
        puVar13 = puVar14;
        dax_dev = pvVar8;
        puVar10 = (uint64_t *)func_0xffff87ff81873cf0(pvVar8, puVar14, var_58h & 0xffffffff);
        if ((0 < (int64_t)puVar10 && puVar10 < puVar25) || (var_58h = (int64_t)puVar10, (int64_t)puVar10 < 0))
        goto code_r0xffff87ff81874085;
        *(undefined8 **)0x20 = (BADSPACEBASE *)&uStack_60;
        uStack_60 = 0xffff87ff818740e8;
        pvVar12 = addr;
        unaff_RBP = bytes;
        unaff_R12 = iter;
        unaff_R13 = puVar14;
        unaff_R14 = pvVar8;
        unaff_R15 = puVar25;
    }
    *(char *)((int64_t)addr + 0x41) = *(char *)((int64_t)addr + 0x41) + (char)iter;
    *(unsigned long *)((int64_t)*(undefined **)0x20 + -8) = bytes;
    *(uint64_t **)((int64_t)*(undefined **)0x20 + -0x10) = unaff_R13;
    *(void **)((int64_t)*(undefined **)0x20 + -0x18) = unaff_R12;
    *(unsigned long *)((int64_t)*(undefined **)0x20 + -0x20) = unaff_RBP;
    *(void **)((int64_t)*(undefined **)0x20 + -0x28) = pvVar12;
    piVar16 = (int64_t *)((int64_t)*(undefined **)0x20 + -0x80);
    piVar15 = (int64_t *)((int64_t)*(undefined **)0x20 + -0x80);
    *(undefined8 *)((int64_t)*(undefined **)0x20 + -0x30) = *(undefined8 *)(in_GS_OFFSET + -0x77fffffdf490);
    if (*(char *)((int64_t)iter + 3) == '\0') {
    // WARNING: Does not return
        pcVar4 = (code *)invalidInstructionException();
        (*pcVar4)();
    }
    puVar25 = *(uint64_t **)((int64_t)iter + 0x18);
    puVar14 = (uint64_t *)bytes;
    if (puVar25 <= bytes) {
        puVar14 = puVar25;
    }
    piVar24 = (int64_t *)((int64_t)*(undefined **)0x20 + -0x80);
    puVar13 = unaff_R15;
    if (puVar14 == (uint64_t *)0x0) goto code_r0xffff87ff8170dc6c;
    cVar11 = *(char *)iter;
    if (cVar11 != '\x05') {
        if (cVar11 != '\0') {
            if (cVar11 != '\x02') {
                *(int32_t *)addr = *(int32_t *)addr + (int32_t)puVar10;
                cVar11 = (char)puVar25 + (char)*puVar25;
                pcVar22 = (char *)(CONCAT71((unkint7)((uint64_t)puVar25 >> 8), cVar11) + -0x7af0fc06);
                *pcVar22 = *pcVar22 + cVar11;
    // WARNING: Bad instruction - Truncating control flow here
                halt_baddata();
            }
            piVar24 = *(int64_t **)((int64_t)iter + 0x10);
            unaff_R13 = (uint64_t *)(uint64_t)*(uint32_t *)((int64_t)iter + 8);
            puVar13 = (uint64_t *)0x0;
            goto code_r0xffff87ff8170dee7;
        }
        puVar25 = *(uint64_t **)((int64_t)iter + 0x10);
        iVar21 = *(int64_t *)((int64_t)iter + 8);
        puVar13 = (uint64_t *)0x0;
        do {
            puVar10 = (uint64_t *)(puVar25[1] - iVar21);
            if (puVar14 < (uint64_t *)(puVar25[1] - iVar21)) {
                puVar10 = puVar14;
            }
            if (puVar10 != (uint64_t *)0x0) {
                uVar9 = *puVar25;
                *(uint64_t **)((int64_t)*(undefined **)0x20 + -0x80) = puVar13;
                bytes = uVar9 + iVar21;
                *(undefined8 *)((int64_t)*(undefined **)0x20 + -0x88) = 0xffff87ff8170dcc5;
                iVar5 = func_0xffff87ff81d00410
                                  ((char *)((int64_t)addr + (int64_t)puVar13), bytes, (uint64_t)puVar10 & 0xffffffff);
                iVar6 = (int64_t)iVar5;
                puVar14 = (uint64_t *)((int64_t)puVar14 + (iVar6 - (int64_t)puVar10));
                puVar13 = (uint64_t *)((int64_t)puVar10 + (*(int64_t *)((int64_t)*(undefined **)0x20 + -0x80) - iVar6));
                unaff_R13 = (uint64_t *)((int64_t)puVar10 + (iVar21 - iVar6));
                puVar10 = unaff_R13;
                unaff_R15 = puVar25;
                if (unaff_R13 < (uint64_t *)puVar25[1]) goto code_r0xffff87ff8170dd08;
                puVar10 = (uint64_t *)0x0;
                unaff_R15 = puVar25 + 2;
                if (puVar14 == (uint64_t *)0x0) goto code_r0xffff87ff8170dd08;
            }
            puVar25 = puVar25 + 2;
            iVar21 = 0;
        } while( true );
    }
    bytes = *(int64_t *)((int64_t)iter + 8) + *(int64_t *)((int64_t)iter + 0x10);
    *(undefined8 *)((int64_t)*(undefined **)0x20 + -0x88) = 0xffff87ff8170dc55;
    iVar5 = func_0xffff87ff81d00410(addr, bytes, (uint64_t)puVar14 & 0xffffffff);
    puVar13 = (uint64_t *)((int64_t)puVar14 - (int64_t)iVar5);
    *(int64_t *)((int64_t)iter + 8) = (int64_t)(*(int64_t *)((int64_t)iter + 8) + (int64_t)puVar13);
    iVar21 = *(int64_t *)((int64_t)iter + 0x18);
    piVar15 = (int64_t *)((int64_t)*(undefined **)0x20 + -0x80);
code_r0xffff87ff8170dc64:
    *(int64_t *)((int64_t)iter + 0x18) = iVar21 - (int64_t)puVar13;
    puVar14 = puVar13;
    piVar24 = piVar15;
    unaff_R14 = addr;
    puVar13 = unaff_R15;
code_r0xffff87ff8170dc6c:
    addr = unaff_R14;
    piVar15 = piVar24;
    if (piVar15[10] == *(int64_t *)(in_GS_OFFSET + -0x77fffffdf490)) {
        return puVar14;
    }
    piVar15[-1] = 0xffff87ff8170e001;
    auVar29 = sym.__stack_chk_fail();
    do {
        uVar9 = 0;
        while( true ) {
            piVar24 = (int64_t *)((0x1000L << ((uint8_t)uVar9 & 0x3f)) - 1U & bytes);
            while( true ) {
                puVar25 = auVar29._8_8_;
                puVar1 = (uint8_t *)((int64_t)puVar14 + 0xb90075);
                uVar2 = *puVar1;
                *puVar1 = *puVar1 + (uint8_t)uVar9;
                *auVar29._0_8_ = *auVar29._0_8_ + auVar29[0] + CARRY1(uVar2, (uint8_t)uVar9);
                *(char *)((int64_t)puVar14 + 0x107440e6) = *(char *)((int64_t)puVar14 + 0x107440e6) + auVar29[0];
                iVar5 = 0x1000;
                cVar11 = (char)puVar14 + auVar29[8];
                puVar14 = (uint64_t *)CONCAT71((unkint7)((uint64_t)puVar14 >> 8), cVar11);
                piVar16 = piVar15;
                if ((char)unaff_R13[8] != '\x01' && cVar11 != '\0') goto code_r0xffff87ff8170deeb;
                uVar9 = 0x1000;
                if ((int64_t *)0xfff < piVar24) break;
                if (puVar14 <= puVar25) {
                    puVar25 = puVar14;
                }
                *piVar15 = (int64_t)puVar25;
                bytes = ((int64_t)unaff_R13 - _obj.vmemmap_base >> 6) * 0x1000 + _obj.page_offset_base +
                        (int64_t)piVar24;
                piVar15[-1] = 0xffff87ff8170de73;
                uVar7 = sym.__memcpy_flushcache((char *)((int64_t)addr + (int64_t)puVar13));
                iVar21 = *piVar15;
                puVar13 = (uint64_t *)((int64_t)puVar13 + iVar21);
                puVar14 = (uint64_t *)((int64_t)puVar14 - iVar21);
                if (puVar14 == (uint64_t *)0x0) goto code_r0xffff87ff8170dec8;
                piVar24 = (int64_t *)((int64_t)piVar24 + iVar21);
                auVar29._8_8_ = 0x1000;
                auVar29._0_8_ = uVar7;
            }
            do {
                pcVar22 = (char *)piVar15[2];
                *piVar15 = (int64_t)puVar25;
                piVar15[-1] = 0xffff87ff8170deb8;
                unaff_R13 = (uint64_t *)func_0xffff87ff8170d680();
                puVar25 = (uint64_t *)*piVar15;
                if (unaff_R13 == (uint64_t *)0x0) goto code_r0xffff87ff8170dec8;
            } while (unaff_R13 == (uint64_t *)0x406);
            *(char *)(uVar9 + 0x402fd) = *(char *)(uVar9 + 0x402fd) + (char)unaff_R13;
            *pcVar22 = *pcVar22 + (char)uVar9;
            *(char *)unaff_R13 = (char)*unaff_R13 + (char)unaff_R13;
            if ((((uint64_t)unaff_R13 & 1) != 0) || ((unaff_R13[6] & 0xf0000800) == 0xf0000000)) {
    // WARNING: Does not return
                pcVar4 = (code *)invalidInstructionException();
                (*pcVar4)();
            }
            auVar29._8_8_ = puVar25;
            auVar29._0_8_ = piVar15[1];
            bytes = piVar15[1] + (int64_t)puVar13;
            if ((*unaff_R13 & 0x40) == 0) break;
            uVar9 = (uint64_t)(uint8_t)unaff_R13[8];
        }
    } while( true );
code_r0xffff87ff8170dd08:
    *(uint64_t **)((int64_t)iter + 8) = puVar10;
    iVar21 = (int64_t)iter + 0x10;
    if (*(char *)iter != '\x05') {
        iVar21 = *(int64_t *)((int64_t)iter + 0x10);
    }
    *(uint64_t **)((int64_t)iter + 0x10) = unaff_R15;
    *(int64_t *)((int64_t)iter + 0x20) = *(int64_t *)((int64_t)iter + 0x20) - ((int64_t)unaff_R15 - iVar21 >> 4);
    iVar21 = *(int64_t *)((int64_t)iter + 0x18);
    goto code_r0xffff87ff8170dc64;
code_r0xffff87ff8170deeb:
    while( true ) {
        piVar15 = (int64_t *)((int64_t)piVar16 + -8);
        *(int64_t **)((int64_t)piVar16 + -8) = piVar24;
        *(uint8_t *)(bytes + 0x1000) = *(uint8_t *)(bytes + 0x1000) | (uint8_t)((uint64_t)puVar14 >> 8);
        iVar26 = (int32_t)unaff_R13;
        puVar25 = (uint64_t *)(uint64_t)(uint32_t)((int32_t)puVar25 - iVar26);
        uVar9 = (uint64_t)(iVar5 + iVar26 & 0xfff);
        if (puVar14 < puVar25) {
            puVar25 = puVar14;
        }
        if ((uint64_t *)(bytes + -uVar9) < puVar25) {
            puVar25 = (uint64_t *)(bytes + -uVar9);
        }
        iVar21 = *piVar24;
        *(uint64_t **)((int64_t)piVar16 + -8) = puVar25;
        bytes = ((int64_t)(((uint64_t)((uint32_t)(iVar5 + iVar26) >> 0xc) * 0x40 + iVar21) - _obj.vmemmap_base) >> 6) *
                0x1000 + _obj.page_offset_base + uVar9;
        *(undefined8 *)((int64_t)piVar16 + -0x10) = 0xffff87ff8170df44;
        sym.__memcpy_flushcache((char *)((int64_t)addr + (int64_t)puVar13));
        iVar21 = *(int64_t *)((int64_t)piVar16 + -8);
        puVar13 = (uint64_t *)((int64_t)puVar13 + iVar21);
        uVar27 = iVar26 + (int32_t)iVar21;
        unaff_R13 = (uint64_t *)(uint64_t)uVar27;
        if (*(uint32_t *)(piVar24 + 1) == uVar27) {
            piVar24 = piVar24 + 2;
            unaff_R13 = (uint64_t *)0x0;
        }
        puVar14 = (uint64_t *)((int64_t)puVar14 - iVar21);
        piVar16 = (int64_t *)((int64_t)piVar16 + -8);
        if (puVar14 == (uint64_t *)0x0) break;
code_r0xffff87ff8170dee7:
        iVar5 = *(int32_t *)((int64_t)piVar24 + 0xc);
        puVar25 = (uint64_t *)(uint64_t)*(uint32_t *)(piVar24 + 1);
        bytes = 0x1000;
    }
    *(uint64_t **)((int64_t)iter + 8) = unaff_R13;
    iVar21 = *(int64_t *)((int64_t)iter + 0x10);
    *(int64_t **)((int64_t)iter + 0x10) = piVar24;
    *(int64_t *)((int64_t)iter + 0x20) = *(int64_t *)((int64_t)iter + 0x20) - ((int64_t)piVar24 - iVar21 >> 4);
    iVar21 = *(int64_t *)((int64_t)iter + 0x18);
    unaff_R15 = puVar13;
    goto code_r0xffff87ff8170dc64;
code_r0xffff87ff8170dec8:
    *(int64_t *)((int64_t)iter + 8) = (int64_t)(*(int64_t *)((int64_t)iter + 8) + (int64_t)puVar13);
    iVar21 = *(int64_t *)((int64_t)iter + 0x18);
    unaff_R15 = puVar13;
    goto code_r0xffff87ff8170dc64;
}
