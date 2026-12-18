### dev_pagemap_lazy_sysfs_release @ 0xffff87ff81360c10

// WARNING: Control flow encountered bad instruction data
// WARNING: Possible PIC construction at 0xffff87ff8133dbb0: Changing call to branch
// WARNING: Possible PIC construction at 0xffff87ff8133dc60: Changing call to branch
// WARNING: Possible PIC construction at 0xffff87ff81313282: Changing call to branch
// WARNING: Removing unreachable block (ram,0xffff87ff8133dc65)
// WARNING: Removing unreachable block (ram,0xffff87ff8133b290)
// WARNING: Removing unreachable block (ram,0xffff87ff8133b190)
// WARNING: Removing unreachable block (ram,0xffff87ff8133b254)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b660)
// WARNING: Removing unreachable block (ram,0xffff87ff8117add0)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b200)
// WARNING: Removing unreachable block (ram,0xffff87ff8117ae02)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b207)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b467)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b215)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b460)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b22e)
// WARNING: Removing unreachable block (ram,0xffff87ff8117ae3b)
// WARNING: Removing unreachable block (ram,0xffff87ff8117ae6f)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af68)
// WARNING: Removing unreachable block (ram,0xffff87ff8117aeb9)
// WARNING: Removing unreachable block (ram,0xffff87ff8117aecc)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b08f)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b0a7)
// WARNING: Removing unreachable block (ram,0xffff87ff8117aef1)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b0ac)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af0a)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af0f)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af40)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af46)
// WARNING: Removing unreachable block (ram,0xffff87ff8117b63f)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af59)
// WARNING: Removing unreachable block (ram,0xffff87ff8117af22)
// WARNING: Removing unreachable block (ram,0xffff87ff8117ae4b)
// WARNING: Removing unreachable block (ram,0xffff87ff8133b1b0)
// WARNING: Removing unreachable block (ram,0xffff87ff81338d90)
// WARNING: Removing unreachable block (ram,0xffff87ff81338e44)
// WARNING: Removing unreachable block (ram,0xffff87ff81338dad)
// WARNING: Removing unreachable block (ram,0xffff87ff81338dc6)
// WARNING: Removing unreachable block (ram,0xffff87ff81338dea)
// WARNING: Removing unreachable block (ram,0xffff87ff81338df4)
// WARNING: Removing unreachable block (ram,0xffff87ff81338e0b)
// WARNING: Removing unreachable block (ram,0xffff87ff8133dbb5)
// WARNING: Removing unreachable block (ram,0xffff87ff81313287)
// WARNING: Variable defined which should be unmapped: var_1ch
// WARNING: [rz-ghidra] Detected overlap for variable var_7ah
// WARNING: [rz-ghidra] Detected overlap for variable var_40h
// WARNING: [rz-ghidra] Detected overlap for variable var_7eh

void dev_pagemap_lazy_sysfs_release(void *kobj)
{
    uint64_t *puVar1;
    int32_t *piVar2;
    undefined (*pauVar3) [16];
    undefined auVar4 [16];
    uint8_t uVar5;
    char *pcVar6;
    uint64_t *puVar7;
    code *pcVar8;
    undefined auVar9 [16];
    char cVar10;
    int32_t iVar11;
    int32_t iVar12;
    void *pvVar13;
    uint64_t *puVar14;
    uint64_t *puVar15;
    uint64_t uVar16;
    char *in_RAX;
    char cVar17;
    uint64_t uVar18;
    uint64_t extraout_RDX;
    char unaff_BL;
    undefined *puVar19;
    undefined8 *puVar20;
    uint32_t uVar21;
    int64_t unaff_RBP;
    int64_t *piVar22;
    uint64_t in_R8;
    int16_t iVar23;
    int64_t iVar24;
    uint64_t *unaff_R12;
    int64_t iVar25;
    undefined8 unaff_R13;
    int32_t iVar26;
    undefined8 unaff_R14;
    int64_t iVar27;
    undefined8 unaff_R15;
    int64_t in_GS_OFFSET;
    bool bVar28;
    uint64_t unaff_retaddr;
    undefined8 in_stack_00000008;
    undefined8 uStack_a8;
    int64_t var_a0h;
    uint64_t *puStack_98;
    int64_t var_90h;
    int64_t var_88h;
    void *pvStack_80;
    int64_t var_78h;
    int64_t var_70h;
    int64_t var_50h;
    undefined auStack_48 [4];
    int64_t var_44h;
    int64_t var_30h;
    int64_t var_1ch;
    
    *(char *)((int64_t)kobj + -0x79f0ef05) = *(char *)((int64_t)kobj + -0x79f0ef05) + (char)in_RAX;
    *in_RAX = *in_RAX;
    *in_RAX = *in_RAX + (char)in_RAX;
    uVar16 = (uint64_t)_obj.kernel_map_base;
    pvVar13 = (void *)((int64_t)kobj - uVar16);
    uVar18 = _obj.phys_base;
    if (kobj <= pvVar13) {
        uVar16 = uVar16 - _obj.page_offset_base;
        uVar18 = uVar16;
    }
    puVar14 = (uint64_t *)(((int64_t)pvVar13 + uVar18 >> 0xc) * 0x40 + _obj.vmemmap_base);
    uVar18 = puVar14[1];
    if ((uVar18 & 1) != 0) {
        puVar14 = (uint64_t *)(uVar18 - 1);
    }
    pcVar6 = (char *)*puVar14;
    if (((uint64_t)pcVar6 & 0x800) != 0) {
        *(char *)((int64_t)kobj + 0x48082454) = *(char *)((int64_t)kobj + 0x48082454) + (char)uVar16;
        piVar22 = (int64_t *)(uint64_t)(uint32_t)puVar14[1];
        *(char *)piVar22 = (char)*piVar22 + unaff_BL;
        *pcVar6 = *pcVar6 + (char)in_R8;
        uVar18 = CONCAT44(*(undefined4 *)0xffff87ff8234c5b4, _obj.kernel_map_base);
        pvVar13 = (void *)((int64_t)kobj - uVar18);
        uVar16 = _obj.phys_base;
        if (kobj <= pvVar13) {
            uVar18 = uVar18 - _obj.page_offset_base;
            uVar16 = uVar18;
        }
        puVar14 = (uint64_t *)(((int64_t)pvVar13 + uVar16 >> 0xc) * 0x40 + _obj.vmemmap_base);
        if ((puVar14[1] & 1) == 0) {
            *(char *)piVar22 = (char)*piVar22 + (char)kobj;
            *(char *)puVar14 = (char)*puVar14 + (char)in_R8;
        } else {
            puVar14 = (uint64_t *)(puVar14[1] - 1);
        }
        if ((*puVar14 & 0x800) == 0) {
            puVar14 = (uint64_t *)0x0;
        }
        *(undefined8 *)((int64_t)kobj + (uint64_t)*(uint32_t *)(piVar22 + 5)) = 0;
        if (kobj != (void *)0x0) {
            do {
                uVar16 = *piVar22 + *(int64_t *)(in_GS_OFFSET + -0x77fffffe6578);
                iVar27 = *(int64_t *)(uVar16 + 8);
                if (*(uint64_t **)(uVar16 + 0x10) != puVar14) {
                    *(char *)(unaff_RBP + 0x48) = *(char *)(unaff_RBP + 0x48) + (char)kobj;
                    var_88h._6_2_ = 1;
                    pvStack_80 = kobj;
                    var_78h = (int64_t)kobj;
                    goto code_r0xffff87ff8133db2a;
                }
                *(char *)((int64_t)kobj + 0x448b4100) = *(char *)((int64_t)kobj + 0x448b4100) + (char)uVar18;
                uVar18 = iVar27 + 1;
                *(uint64_t *)((int64_t)kobj + (uVar16 & 0xffffffffffffff28)) = in_R8;
                pauVar3 = (undefined (*) [16])(in_GS_OFFSET + *piVar22);
                auVar4 = *pauVar3;
                auVar9._8_8_ = iVar27;
                auVar9._0_8_ = in_R8;
                if (auVar9 == auVar4) {
                    *(void **)*pauVar3 = kobj;
                    *(uint64_t *)(*pauVar3 + 8) = uVar18;
                    uVar16 = in_R8;
                    iVar24 = iVar27;
                } else {
                    uVar16 = auVar4._0_8_;
                    iVar24 = auVar4._8_8_;
                }
                in_R8 = in_R8 ^ uVar16;
            } while (iVar27 != iVar24 || in_R8 != 0);
        }
        return;
    }
    *(char *)(unaff_RBP + 0x53) = *(char *)(unaff_RBP + 0x53) + (char)uVar18;
    if ((*puVar14 & 0x40) == 0) {
code_r0xffff87ff812dc7da:
    // WARNING: Does not return
        pcVar8 = (code *)invalidInstructionException();
        (*pcVar8)();
    }
    uVar5 = (uint8_t)puVar14[8];
    uVar18 = (uint64_t)uVar5;
    if (uVar5 == 0) goto code_r0xffff87ff812dc7da;
    uVar21 = (uint32_t)uVar5;
    func_0xffff87ff812db9c0(puVar14, -(int32_t)(0x1000L << (uVar5 & 0x3f)));
    iVar11 = (int32_t)in_R8;
    bVar28 = (*puVar14 & 0x40) != 0;
    LOCK();
    piVar2 = (int32_t *)((int64_t)puVar14 + 0x34);
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    puVar15 = puVar14;
    if (*piVar2 != 0) {
        if ((!bVar28) && (uVar5 != 0)) {
            do {
                iVar11 = uVar21 - 1;
                uVar21 = CONCAT22((int16_t)((uint32_t)iVar11 >> 0x10), 
                                  CONCAT11((char)((uint32_t)iVar11 >> 8) + (char)(uVar18 >> 8), (uint8_t)iVar11));
                uVar18 = (uint64_t)uVar21;
                puVar15 = puVar14 + (int64_t)((int32_t)puVar15 << ((uint8_t)iVar11 & 0x1f)) * 8;
                if (3 < uVar21) {
                    unaff_retaddr = (uint64_t)(uVar21 - 1);
                    puVar19 = &stack0xfffffffffffffff0;
                    in_stack_00000008 = 1;
                    unaff_R12 = puVar14;
                    goto code_r0xffff87ff813109c0;
                }
                func_0xffff87ff81313080(puVar15, uVar18);
            } while (uVar21 != 0);
        }
        return;
    }
    if (3 < uVar21) {
        puVar19 = &stack0x00000010;
code_r0xffff87ff813109c0:
        *(undefined8 *)(puVar19 + -8) = unaff_R15;
        *(undefined8 *)(puVar19 + -0x10) = unaff_R14;
        *(undefined8 *)(puVar19 + -0x18) = unaff_R13;
        *(uint64_t **)(puVar19 + -0x20) = unaff_R12;
        *(undefined8 *)(puVar19 + -0x28) = in_stack_00000008;
        *(uint64_t *)(puVar19 + -0x30) = unaff_retaddr;
        uVar18 = *puVar15;
        *(undefined4 *)(puVar19 + -0x54) = 0;
        *(int64_t *)(puVar19 + -0x68) = (int64_t)puVar15 - _obj.vmemmap_base >> 6;
        iVar27 = *(int64_t *)((uVar18 >> 0x3a) * 8 + -0x78007d48d020) +
                 (uint64_t)((uint32_t)(uVar18 >> 0x37) & 7) * 0x600;
        *(int64_t *)(puVar19 + -0x60) = iVar27;
        *(char *)((uint64_t)uVar21 + 0x3145086d) = *(char *)((uint64_t)uVar21 + 0x3145086d) + -0x20;
        piVar2 = (int32_t *)(iVar27 + -10);
        *piVar2 = *piVar2 + 1;
    // WARNING: Bad instruction - Truncating control flow here
        halt_baddata();
    }
    *(char *)(uVar18 + 0x57) = *(char *)(uVar18 + 0x57) + bVar28;
    iVar24 = (int64_t)puVar14 - _obj.vmemmap_base >> 6;
    cVar10 = func_0xffff87ff81310210(puVar14, iVar24, uVar21);
    if (cVar10 == '\0') {
        return;
    }
    *(char *)((int64_t)puVar14 + 0xd8d4813) = *(char *)((int64_t)puVar14 + 0xd8d4813) + (char)uVar18;
    uVar16 = puVar14[4];
    iVar27 = *(int64_t *)(uVar18 + (extraout_RDX >> 0x3a) * 8);
    iVar26 = (int32_t)unaff_R14;
    uVar18 = (uint64_t)((uint32_t)(extraout_RDX >> 0x37) & 7);
    iVar25 = uVar18 * 0x600 + iVar27;
    var_1ch._0_4_ = iVar26;
    if (iVar26 < 3) {
code_r0xffff87ff813130ef:
        iVar27 = *(int64_t *)(iVar27 + 0x68 + uVar18 * 0x600) + *(int64_t *)(in_GS_OFFSET + -0x77fffffe6578);
        iVar12 = sym._raw_spin_trylock(iVar27, (int32_t)uVar16);
        iVar11 = iVar26;
        if ((iVar12 != 0) && (iVar27 != 0)) {
            func_0xffff87ff81311690(iVar25, iVar27, puVar14, (int32_t)var_1ch, uVar21);
            func_0xffff87ff81d12a00(iVar27);
            return;
        }
    } else {
        var_1ch._0_4_ = 1;
        *(char *)(uVar18 + 4) = *(char *)(uVar18 + 4) + (char)((uint64_t)puVar14 >> 8);
        if (iVar26 != 4) goto code_r0xffff87ff813130ef;
    }
    iVar27 = iVar25 + 0x4e0;
    uVar18 = (uint64_t)uVar21;
    puVar15 = (uint64_t *)sym._raw_spin_lock_irqsave(iVar27);
    if ((*(int64_t *)(iVar25 + 0xb8) != 0) || (iVar11 == 4)) {
        *(char *)(uVar18 - 0x1076b71a) = *(char *)(uVar18 - 0x1076b71a) + (char)uVar18;
        iVar11 = func_0xffff87ff813101a0();
    }
    func_0xffff87ff813105b0(puVar14, iVar24, iVar25, (uint64_t)uVar21, iVar11, 0);
    puVar20 = (undefined8 *)&stack0x00000018;
code_r0xffff87ff81d12610:
    *(undefined8 *)((int64_t)puVar20 + -8) = 0xffff87ff81d1261b;
    func_0xffff87ff81d12a00(iVar27);
    if (((uint64_t)puVar15 & 0x200) != 0) {
        *(undefined8 *)((int64_t)puVar20 + -8) = 0xffff87ff81d12629;
        func_0xffff87ff81d00af0();
    }
    return;
    while (iVar27 == 0) {
code_r0xffff87ff8133db2a:
        uVar18 = puVar14[5];
        uVar16 = puVar14[4];
        *(uint64_t *)((int64_t)pvStack_80 + (uint64_t)*(uint32_t *)(piVar22 + 5)) = uVar16;
        iVar23 = (int16_t)uVar18 - var_88h._6_2_;
        _auStack_48 = CONCAT62((unkint6)(uVar18 >> 0x10), iVar23);
        if (((iVar23 == 0) || (iVar27 = 0, uVar16 == 0)) && (iVar27 = 0, (uVar18 >> 0x1f & 1) == 0)) {
            iVar27 = piVar22[(*puVar14 >> 0x3a) + 0x17];
            uStack_a8 = 0xffff87ff8133db85;
            var_90h = uVar18;
            puStack_98 = (uint64_t *)sym._raw_spin_lock_irqsave(iVar27);
            uVar18 = var_90h;
        }
        uStack_a8 = 0xffff87ff8133db21;
        puVar15 = puVar14;
        cVar10 = func_0xffff87ff81338780((int32_t)piVar22[1], puVar14, uVar16, uVar18, var_78h, _auStack_48);
        cVar17 = (char)uVar18;
        if (cVar10 != '\0') {
            if (iVar27 == 0) {
                return;
            }
            if ((iVar23 == 0) && ((uint64_t)piVar22[2] <= *(uint64_t *)(iVar27 + 8))) {
                if (uVar16 == 0) {
                    if ((*(uint8_t *)((int64_t)piVar22 + 10) & 1) != 0) {
                        uStack_a8 = 0xffff87ff8133dd05;
                        cVar10 = sym.__list_del_entry_valid_or_report(puVar14 + 2);
                        if (cVar10 != '\0') {
                            uVar18 = puVar14[2];
                            puVar15 = (uint64_t *)puVar14[3];
                            *(uint64_t **)(uVar18 + 8) = puVar15;
                            *puVar15 = uVar18;
                        }
                        puVar14[2] = 0xdead000000000100;
                        puVar14[3] = 0xdead000000000122;
                    }
                } else {
                    uStack_a8 = 0xffff87ff8133dc2a;
                    cVar10 = sym.__list_del_entry_valid_or_report(puVar14 + 2);
                    if (cVar10 != '\0') {
                        uVar18 = puVar14[2];
                        puVar15 = (uint64_t *)puVar14[3];
                        *(uint64_t **)(uVar18 + 8) = puVar15;
                        *puVar15 = uVar18;
                    }
                    puVar14[2] = 0xde00000000000100;
                    puVar14[3] = 0xde00000000000122;
                    *(int64_t *)(iVar27 + 8) = *(int64_t *)(iVar27 + 8) + -1;
                }
                puVar20 = &uStack_a8;
                uStack_a8 = 0xffff87ff8133dc65;
                puVar15 = puStack_98;
            } else {
                if (uVar16 == 0) {
                    puVar1 = puVar14 + 2;
                    if ((*(uint8_t *)((int64_t)piVar22 + 10) & 1) != 0) {
                        uStack_a8 = 0xffff87ff8133dc91;
                        cVar10 = sym.__list_del_entry_valid_or_report(puVar1);
                        if (cVar10 != '\0') {
                            uVar18 = puVar14[2];
                            puVar15 = (uint64_t *)puVar14[3];
                            *(uint64_t **)(uVar18 + 8) = puVar15;
                            *puVar15 = uVar18;
                        }
                        puVar14[2] = 0xdead000000000100;
                        puVar14[3] = 0xdead000000000122;
                    }
                    *(int64_t *)(iVar27 + 8) = *(int64_t *)(iVar27 + 8) + 1;
                    puVar7 = *(uint64_t **)(iVar27 + 0x18);
                    uStack_a8 = 0xffff87ff8133dcd5;
                    puVar15 = puVar7;
                    cVar10 = sym.__list_add_valid_or_report(puVar1, puVar7, iVar27 + 0x10U);
                    if (cVar10 != '\0') {
                        *(uint64_t **)(iVar27 + 0x18) = puVar1;
                        puVar14[2] = iVar27 + 0x10U;
                        puVar14[3] = (uint64_t)puVar7;
                        *puVar7 = (uint64_t)puVar1;
                    }
                }
                *(char *)((int64_t)puVar14 + 0x48082474) = *(char *)((int64_t)puVar14 + 0x48082474) + cVar17;
                puVar20 = (undefined8 *)((uint64_t)((int32_t)&stack0x00000000 - 0x28) + 0x30);
            }
            goto code_r0xffff87ff81d12610;
        }
    }
    puVar20 = &uStack_a8;
    uStack_a8 = 0xffff87ff8133dbb5;
    puVar15 = puStack_98;
    goto code_r0xffff87ff81d12610;
}
