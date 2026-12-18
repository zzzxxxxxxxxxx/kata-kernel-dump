
===== fmmap_reg_ops (0xffffffffc0201000) body=0xffffffffc0201006 =====

undefined8 fcn.ffffffffc0201006(int64_t arg1)
{
    *(int64_t *)0xffffffffc0204260 = arg1;
    return 1;
}

===== find_tg_by_mmid (0xffffffffc0201020) body=0xffffffffc0201026 =====

int64_t fcn.ffffffffc0201026(int64_t arg1)
{
    int64_t *piVar1;
    int32_t *piVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t in_GS_OFFSET;
    
    iVar3 = *(int64_t *)0xffffffffc0204270 + -0x48;
    iVar4 = iVar3;
    if (*(int64_t *)0xffffffffc0204270 != -0x3fdfbd90) {
        do {
            if (*(uint64_t *)(iVar4 + 0x78) ==
                (*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff)) {
                if (*(int64_t *)(iVar4 + 0x68) != 0) {
                    return *(int64_t *)(iVar4 + 0x68);
                }
                break;
            }
            piVar1 = (int64_t *)(iVar4 + 0x48);
            iVar4 = *piVar1 + -0x48;
        } while (*piVar1 != -0x3fdfbd90);
        do {
            if (*(uint64_t *)(iVar3 + 0x78) == (arg1 & 0xffffffffffffU)) {
                iVar3 = *(int64_t *)(iVar3 + 0x68);
                *(int64_t *)(iVar4 + 0x68) = iVar3;
                LOCK();
                piVar2 = (int32_t *)(iVar3 + 4);
                *piVar2 = *piVar2 + 1;
                UNLOCK();
                return *(int64_t *)(iVar4 + 0x68);
            }
            piVar1 = (int64_t *)(iVar3 + 0x48);
            iVar3 = *piVar1 + -0x48;
        } while (*piVar1 != -0x3fdfbd90);
    }
    return 0;
}

===== fmmap_may_split (0xffffffffc02010c0) body=0xffffffffc02010c6 =====

undefined8 fcn.ffffffffc02010c6(void)
{
    return 0xffffffea;
}

===== vmm_default_unreg (0xffffffffc02010d0) body=0xffffffffc02010d6 =====

undefined8 fcn.ffffffffc02010d6(int64_t arg1)
{
    func_0xffffffff81cdb5b0(0xffffffffc0204030, *(undefined2 *)(arg1 + 0xe));
    return 0;
}

===== vmm_default_reg (0xffffffffc02010f0) body=0xffffffffc02010f6 =====

uint64_t fcn.ffffffffc02010f6(void)
{
    uint64_t uVar1;
    int64_t iVar2;
    int64_t in_GS_OFFSET;
    
    uVar1 = *(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560);
    iVar2 = func_0xffffffff81cdb6f0(0xffffffffc0204030, 0, 0xffff, 0xcc0);
    if (-1 < (int32_t)iVar2) {
        return iVar2 << 0x30 | uVar1 & 0xffffffffffff;
    }
    return (int64_t)(int32_t)iVar2;
}

===== fmmap_find_special_page (0xffffffffc0201140) body=0xffffffffc0201146 =====

int64_t fcn.ffffffffc0201146(int64_t arg1, int64_t arg2)
{
    int64_t iVar1;
    uint64_t uVar2;
    
    iVar1 = *(int64_t *)(arg1 + 0x90);
    if (iVar1 != 0) {
        uVar2 = arg2 - *(int64_t *)(iVar1 + 0x30);
        if ((-1 < (int64_t)uVar2) && ((uVar2 & 0xfff) == 0)) {
            return *(int64_t *)((uVar2 >> 0xc) * 0x10 + 0x88 + iVar1) * 0x40 + *(int64_t *)0xffffffff8234c5b8;
        }
        func_0xffffffff811545a0(0xffffffffc0206190, 0x104);
    }
    return 0;
}

===== find_or_create_self_tg (0xffffffffc0201190) body=0xffffffffc0201196 =====

void fcn.ffffffffc0201196(void)
{
    undefined8 *puVar1;
    int64_t iVar2;
    undefined8 *puVar3;
    int64_t in_GS_OFFSET;
    
    puVar1 = *(undefined8 **)0xffffffffc0204270;
    do {
        if (puVar1 == (undefined8 *)0xffffffffc0204270) {
            puVar3 = (undefined8 *)0x0;
code_r0xffffffffc02011ee:
            iVar2 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc8, 0xdc0, 0x18);
            if (iVar2 == 0) {
                return;
            }
            *(int64_t *)(iVar2 + 8) = iVar2 + 8;
            *(int64_t *)(iVar2 + 0x10) = iVar2 + 8;
            LOCK();
            *(int32_t *)(iVar2 + 4) = *(int32_t *)(iVar2 + 4) + 1;
            UNLOCK();
            puVar3[0xd] = iVar2;
            return;
        }
        puVar3 = puVar1 + -9;
        if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) == puVar1[6]) {
            if ((puVar3 != (undefined8 *)0x0) && (puVar1[4] != 0)) {
                return;
            }
            goto code_r0xffffffffc02011ee;
        }
        puVar1 = (undefined8 *)*puVar1;
    } while( true );
}

===== fmmap_open (0xffffffffc0201220) body=0xffffffffc0201226 =====

undefined8 fcn.ffffffffc0201226(undefined8 placeholder_0, int64_t arg2, int64_t arg_c8h)
{
    int64_t *piVar1;
    uint32_t *puVar2;
    int32_t *piVar3;
    uint32_t uVar4;
    undefined8 *puVar5;
    int64_t iVar6;
    int64_t *piVar7;
    char cVar8;
    int32_t iVar9;
    int32_t *piVar10;
    undefined8 uVar11;
    int64_t in_GS_OFFSET;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    puVar5 = *(undefined8 **)0xffffffffc0204270;
    do {
        if (puVar5 == (undefined8 *)0xffffffffc0204270) {
code_r0xffffffffc02012b0:
            piVar10 = (int32_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd8, 0xdc0, 0x80);
            if (piVar10 == (int32_t *)0x0) {
                func_0xffffffff81d0db90(0xffffffffc0204280);
                uVar11 = 0xfffffff4;
            } else {
                iVar6 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                LOCK();
                piVar3 = (int32_t *)(*(int64_t *)(iVar6 + 0x4a8) + 0x8c);
                *piVar3 = *piVar3 + 1;
                UNLOCK();
                *(undefined8 *)(piVar10 + 0x10) = *(undefined8 *)(iVar6 + 0x4a8);
                piVar10[6] = -0x3fdfbd60;
                piVar10[7] = -1;
                iVar9 = func_0xffffffff81337040(piVar10 + 2, *(undefined8 *)(iVar6 + 0x4a8));
                piVar7 = *(int64_t **)0xffffffffc0204278;
                if (iVar9 == 0) {
                    *(uint64_t *)(piVar10 + 0x1e) = *(uint64_t *)(iVar6 + 0x560) & 0xffffffffffff;
                    piVar1 = (int64_t *)(piVar10 + 0x12);
                    cVar8 = func_0xffffffff81729e20(piVar1, piVar7, 0xffffffffc0204270);
                    if (cVar8 != '\0') {
                        *(int64_t **)0xffffffffc0204278 = piVar1;
                        piVar10[0x12] = -0x3fdfbd90;
                        piVar10[0x13] = -1;
                        *(int64_t **)(piVar10 + 0x14) = piVar7;
                        *piVar7 = (int64_t)piVar1;
                    }
                    *(int32_t **)(piVar10 + 0x16) = piVar10 + 0x16;
                    *(int32_t **)(piVar10 + 0x18) = piVar10 + 0x16;
                    iVar6 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560);
                    *(int64_t *)(piVar10 + 0x1c) = iVar6;
                    LOCK();
                    puVar2 = (uint32_t *)(iVar6 + 0x28);
                    uVar4 = *puVar2;
                    *puVar2 = *puVar2 + 1;
                    UNLOCK();
                    if (uVar4 == 0) {
                        func_0xffffffff817159d0(iVar6 + 0x28, 2);
                    } else if ((int32_t)(uVar4 + 1 | uVar4) < 0) {
                        func_0xffffffff817159d0(iVar6 + 0x28, 1);
                    }
                    *(int32_t **)(arg2 + 200) = piVar10;
code_r0xffffffffc020128c:
                    func_0xffffffff811841f0(obj.__this_module);
                    LOCK();
                    *piVar10 = *piVar10 + 1;
                    UNLOCK();
                    func_0xffffffff81d0db90(0xffffffffc0204280);
                    uVar11 = 0;
                } else {
                    func_0xffffffff81d0db90(0xffffffffc0204280);
                    func_0xffffffff812dc810(piVar10);
                    uVar11 = 0xfffffff2;
                }
            }
            return uVar11;
        }
        piVar10 = (int32_t *)(puVar5 + -9);
        if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) == puVar5[6]) {
            if (piVar10 != (int32_t *)0x0) goto code_r0xffffffffc020128c;
            goto code_r0xffffffffc02012b0;
        }
        puVar5 = (undefined8 *)*puVar5;
    } while( true );
}

===== fmmap_apply_pte (0xffffffffc02013f0) body=0xffffffffc02013f6 =====

undefined8 fcn.ffffffffc02013f6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    int64_t iVar1;
    uint64_t uVar2;
    uint64_t uVar3;
    uint64_t uVar4;
    
    iVar1 = *(int64_t *)(arg3 + 0x90);
    uVar3 = arg2 - *(int64_t *)(iVar1 + 0x30);
    if (((int64_t)uVar3 < 0) || ((uVar3 & 0xfff) != 0)) {
        func_0xffffffff811545a0(0xffffffffc0206190, 0xd3);
    } else {
        if (iVar1 != 0) {
            uVar2 = *(uint64_t *)(arg3 + 0x18);
            uVar3 = *(int64_t *)((uVar3 >> 0xc) * 0x10 + 0x88 + iVar1) << 0xc;
            if (uVar2 == 0) {
                uVar2 = uVar3 & *(uint64_t *)0xffffffff8234f8a0;
            } else {
                uVar4 = (uint64_t)((uint32_t)uVar2 & 1);
                if (uVar4 != 0) {
                    uVar2 = uVar2 & *(uint64_t *)0xffffffff82b72f78;
                }
                uVar2 = (uVar4 - 1 ^ uVar3) & *(uint64_t *)0xffffffff8234f8a0 & 0xfffffffffffff000 | uVar2;
            }
            func_0xffffffff81069950(arg1, uVar2 | 0x200);
            return 0;
        }
        func_0xffffffff811545a0(0xffffffffc02061b0, 0xd8);
    }
    return 0xfffffff2;
}

===== fmmap_register_node (0xffffffffc02014c0) body=0xffffffffc02014c6 =====

int64_t fcn.ffffffffc02014c6
                  (int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg_8h, int64_t arg_10h, int64_t arg_18h,
                  int64_t arg_48h, int64_t arg_50h, int64_t arg_58h, int64_t arg_60h, int64_t arg_68h, int64_t arg_70h,
                  int64_t arg_78h, int64_t arg_80h)
{
    int32_t *piVar1;
    undefined8 uVar2;
    code *pcVar3;
    char cVar4;
    int64_t iVar5;
    int32_t *piVar6;
    int64_t iVar7;
    uint64_t *puVar8;
    int64_t *piVar9;
    int32_t iVar10;
    uint64_t uVar11;
    int32_t iVar12;
    undefined8 *puVar13;
    uint64_t uVar14;
    int64_t in_GS_OFFSET;
    uint8_t uVar15;
    int64_t var_98h;
    int64_t var_90h;
    int64_t var_88h;
    int64_t var_80h;
    int64_t var_78h;
    int64_t var_70h;
    int64_t var_68h;
    int64_t var_60h;
    int64_t var_38h;
    
    uVar15 = 0;
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    if (arg2 == 0) {
        iVar5 = -0x16;
        goto code_r0xffffffffc0201736;
    }
    if ((char)arg3 == '\0') {
        if (((uint64_t)arg2 >> 0x3d != 0) ||
           (iVar10 = (int32_t)(arg2 * 8) + 0x28, 0xffffffffffffffd7 < (uint64_t)(arg2 * 8))) {
            var_90h = func_0xffffffff8130ea60(0xffffffffffffffff);
            if (var_90h == 0) goto code_r0xffffffffc0201c10;
            goto code_r0xffffffffc0201b5f;
        }
    } else {
        iVar10 = 0x28;
    }
    uVar11 = (uint64_t)iVar10;
    var_90h = func_0xffffffff8130ea60(uVar11);
    if (var_90h == 0) goto code_r0xffffffffc0201c10;
    if (0x7fffffff < uVar11) {
code_r0xffffffffc0201b5f:
    // WARNING: Does not return
        pcVar3 = (code *)invalidInstructionException();
        (*pcVar3)();
    }
    iVar5 = func_0xffffffff81715de0(var_90h, arg1, uVar11);
    if (iVar5 != 0) {
        func_0xffffffff812cf8c0(var_90h);
        iVar5 = -0xe;
        goto code_r0xffffffffc0201736;
    }
    if (((uint64_t)arg2 >> 0x3c == 0) && ((uint64_t)(arg2 << 4) < 0xffffffffffffff78)) {
        iVar5 = (int64_t)((int32_t)(arg2 << 4) + 0x88);
    } else {
        iVar5 = -1;
    }
    piVar6 = (int32_t *)func_0xffffffff8130ea60(iVar5);
    if (piVar6 == (int32_t *)0x0) goto code_r0xffffffffc0201c06;
    if (((uint64_t)arg2 >> 0x3d == 0) &&
       (var_98h = func_0xffffffff812cf7d0(arg2 * 8, 0xdc0, 0xffffffff), (int64_t *)var_98h != (int64_t *)0x0)) {
        func_0xffffffff81d0f850(*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
        iVar10 = 0;
        uVar11 = 0;
        if ((char)arg3 == '\0') {
            do {
                iVar7 = (int64_t)iVar10;
                uVar2 = *(undefined8 *)(var_90h + 0x28 + iVar7 * 8);
                piVar9 = (int64_t *)(var_98h + uVar11 * 8);
                iVar5 = func_0xffffffff812e8b20(uVar2, 1, 9, piVar9);
                if (iVar5 != 1) {
                    func_0xffffffff811545a0(0xffffffffc0206258, 0x229, uVar2, iVar5);
                    iVar7 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                    *(int32_t *)(iVar7 + 0xe8) = *(int32_t *)(iVar7 + 0xe8) + 1;
                    func_0xffffffff811483d0(iVar7 + 0xb0);
                    goto code_r0xffffffffc02016bf;
                }
                iVar10 = iVar10 + 1;
                uVar11 = (uint64_t)iVar10;
                *(int64_t *)(piVar6 + iVar7 * 4 + 0x22) = *piVar9 - *(int64_t *)0xffffffff8234c5b8 >> 6;
                *(undefined8 *)(piVar6 + iVar7 * 4 + 0x24) = uVar2;
            } while (uVar11 < (uint64_t)arg2);
code_r0xffffffffc0201860:
            iVar7 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
            *(int32_t *)(iVar7 + 0xe8) = *(int32_t *)(iVar7 + 0xe8) + 1;
            func_0xffffffff811483d0(iVar7 + 0xb0);
            uVar2 = *(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
            *(int64_t *)(piVar6 + 0x1c) = arg2;
            *(undefined8 *)(piVar6 + 0x16) = uVar2;
            iVar7 = (*(code *)**(undefined8 **)0xffffffffc0204260)(piVar6);
            *(int64_t *)(piVar6 + 2) = iVar7;
            if (iVar7 < 0) {
                func_0xffffffff811545a0(0xffffffffc02062a0, 0x239);
            } else {
                iVar12 = (int32_t)arg1 + 0x10;
                func_0xffffffff81d001c0();
                if (iVar12 == 0) {
                    piVar1 = piVar6 + 0x1e;
                    piVar6[6] = 0;
                    *(int32_t **)(piVar6 + 0x1e) = piVar1;
                    *(int32_t **)(piVar6 + 0x20) = piVar1;
                    *(int32_t **)(piVar6 + 0x12) = piVar6 + 0x12;
                    *(int32_t **)(piVar6 + 0x14) = piVar6 + 0x12;
                    LOCK();
                    *piVar6 = *piVar6 + 1;
                    UNLOCK();
                    func_0xffffffff81d0ec10(0xffffffffc0204280);
                    iVar5 = sym.find_or_create_self_tg();
                    *(int64_t *)(piVar6 + 4) = iVar5;
                    piVar9 = *(int64_t **)(iVar5 + 0x10);
                    cVar4 = func_0xffffffff81729e20(piVar1, piVar9);
                    if (cVar4 != '\0') {
                        *(int32_t **)(iVar5 + 0x10) = piVar1;
                        *(int64_t **)(piVar6 + 0x20) = piVar9;
                        *(int64_t *)(piVar6 + 0x1e) = iVar5 + 8;
                        *piVar9 = (int64_t)piVar1;
                    }
                    func_0xffffffff81d0db90(0xffffffffc0204280);
                    func_0xffffffff812cf8c0(var_90h);
                    func_0xffffffff812cf8c0(var_98h);
                    iVar5 = 0;
                    goto code_r0xffffffffc0201736;
                }
                (*(code *)(*(undefined8 **)0xffffffffc0204260)[1])(piVar6);
            }
        } else {
            uVar11 = *(uint64_t *)(var_90h + 0x20);
            puVar8 = (uint64_t *)
                     func_0xffffffff812f84e0(*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), uVar11);
            if ((puVar8 == (uint64_t *)0x0) || (uVar11 < *puVar8)) {
                iVar5 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                *(int32_t *)(iVar5 + 0xe8) = *(int32_t *)(iVar5 + 0xe8) + 1;
                func_0xffffffff811483d0(iVar5 + 0xb0);
                iVar5 = -0xe;
                goto code_r0xffffffffc0201711;
            }
            piVar9 = &var_68h;
            for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
                *piVar9 = 0;
                piVar9 = piVar9 + (uint64_t)uVar15 * -2 + 1;
            }
            uVar14 = arg2 * 0x1000 + uVar11;
            var_78h = puVar8[2] + 0x40;
            var_70h = *puVar8;
            var_60h = 1;
            while ((puVar8 = (uint64_t *)func_0xffffffff81ce5100(&var_78h, 0xffffffffffffffff),
                   puVar8 != (uint64_t *)0x0 && ((uVar14 == 0 || (*puVar8 < uVar14))))) {
                if ((puVar8[4] & 0xc) == 0) {
                    puVar8[4] = puVar8[4] | 0x20000;
                } else {
                    func_0xffffffff811545a0(0xffffffffc02061e0, 0x1d0);
                }
            }
            iVar10 = func_0xffffffff812e8b20(uVar11, arg2, 9, var_98h);
            iVar5 = *(int64_t *)0xffffffff8234c5b8;
            if (iVar10 == arg2) {
                iVar12 = 0;
                uVar14 = 0;
                do {
                    iVar12 = iVar12 + 1;
                    iVar7 = *(int64_t *)(var_98h + uVar14 * 8);
                    *(uint64_t *)(piVar6 + uVar14 * 4 + 0x24) = uVar14 * 0x1000 + uVar11;
                    *(int64_t *)(piVar6 + uVar14 * 4 + 0x22) = iVar7 - iVar5 >> 6;
                    uVar14 = (uint64_t)iVar12;
                } while (uVar14 < (uint64_t)arg2);
                *(uint64_t *)(piVar6 + 0x18) = uVar11;
                iVar5 = -0xe;
                *(uint64_t *)(piVar6 + 0x1a) = arg2 * 0x1000 + uVar11;
                goto code_r0xffffffffc0201860;
            }
            iVar5 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
            *(int32_t *)(iVar5 + 0xe8) = *(int32_t *)(iVar5 + 0xe8) + 1;
            func_0xffffffff811483d0(iVar5 + 0xb0);
            func_0xffffffff811545a0(0xffffffffc0206218, 0x216, uVar11, arg2, iVar10);
            iVar5 = -0xe;
        }
code_r0xffffffffc02016bf:
        if (0 < iVar10) {
            piVar9 = (int64_t *)var_98h;
            do {
                while( true ) {
                    puVar13 = (undefined8 *)*piVar9;
                    if ((puVar13[1] & 1) != 0) {
                        puVar13 = (undefined8 *)(puVar13[1] - 1);
                    }
                    if ((((uint32_t)((uint64_t)*puVar13 >> 0x37) & 7) != 4) ||
                       (cVar4 = func_0xffffffff8135fd00(puVar13, 1), cVar4 == '\0')) break;
code_r0xffffffffc02016d4:
                    piVar9 = piVar9 + 1;
                    if ((int64_t *)(var_98h + (int64_t)iVar10 * 8) == piVar9) goto code_r0xffffffffc0201711;
                }
                LOCK();
                piVar1 = (int32_t *)((int64_t)puVar13 + 0x34);
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (*piVar1 != 0) goto code_r0xffffffffc02016d4;
                piVar9 = piVar9 + 1;
                func_0xffffffff812bca50();
            } while ((int64_t *)(var_98h + (int64_t)iVar10 * 8) != piVar9);
        }
    } else {
        var_98h = 0;
        iVar5 = -0xc;
    }
code_r0xffffffffc0201711:
    func_0xffffffff812cf8c0(var_90h);
    func_0xffffffff812cf8c0(piVar6);
    func_0xffffffff812cf8c0(var_98h);
code_r0xffffffffc0201736:
    while (var_38h != *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        func_0xffffffff81d051b0();
code_r0xffffffffc0201c06:
        func_0xffffffff812cf8c0(var_90h);
code_r0xffffffffc0201c10:
        iVar5 = -0xc;
    }
    return iVar5;
}

===== put_reg_node_pages (0xffffffffc0201c20) body=0xffffffffc0201c26 =====

void fcn.ffffffffc0201c26(int64_t arg1, int64_t arg_70h)
{
    int32_t *piVar1;
    char cVar2;
    undefined8 *puVar3;
    uint64_t uVar4;
    int32_t iVar5;
    int64_t var_18h;
    
    if (*(int64_t *)(arg1 + 0x70) == 0) {
        return;
    }
    uVar4 = 0;
    iVar5 = 0;
    do {
        while( true ) {
            puVar3 = (undefined8 *)(*(int64_t *)(uVar4 * 0x10 + 0x88 + arg1) * 0x40 + *(int64_t *)0xffffffff8234c5b8);
            if ((puVar3[1] & 1) != 0) {
                puVar3 = (undefined8 *)(puVar3[1] - 1);
            }
            if ((((uint32_t)((uint64_t)*puVar3 >> 0x37) & 7) != 4) ||
               (cVar2 = func_0xffffffff8135fd00(puVar3, 1), cVar2 == '\0')) break;
code_r0xffffffffc0201c40:
            iVar5 = iVar5 + 1;
            uVar4 = (uint64_t)iVar5;
            if (*(uint64_t *)(arg1 + 0x70) <= uVar4) {
                return;
            }
        }
        LOCK();
        piVar1 = (int32_t *)((int64_t)puVar3 + 0x34);
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (*piVar1 != 0) goto code_r0xffffffffc0201c40;
        func_0xffffffff812bca50();
        iVar5 = iVar5 + 1;
        uVar4 = (uint64_t)iVar5;
        if (*(uint64_t *)(arg1 + 0x70) <= uVar4) {
            return;
        }
    } while( true );
}

===== fmmap_remap_node (0xffffffffc0201ce0) body=0xffffffffc0201ce6 =====

int64_t fcn.ffffffffc0201ce6
                  (int64_t arg1, int64_t arg_8h, int64_t arg_48h, int64_t arg_58h, int64_t arg_60h, int64_t arg_78h)
{
    undefined8 *puVar1;
    undefined8 uVar2;
    undefined8 *puVar3;
    int64_t *piVar4;
    char cVar5;
    int32_t iVar6;
    int64_t iVar7;
    uint64_t *puVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    int32_t *piVar11;
    undefined8 *puVar12;
    int64_t iVar13;
    int64_t iVar14;
    uint64_t uVar15;
    int64_t in_GS_OFFSET;
    int64_t var_38h;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    iVar7 = sym.find_tg_by_mmid(*(undefined8 *)arg1);
    if (iVar7 == 0) {
        func_0xffffffff811545a0(0xffffffffc02062c8, 0x12f, *(undefined8 *)arg1);
        func_0xffffffff81d0db90(0xffffffffc0204280);
    } else {
        iVar13 = *(int64_t *)arg1;
        for (puVar1 = *(undefined8 **)(iVar7 + 8); (undefined8 *)(iVar7 + 8) != puVar1; puVar1 = (undefined8 *)*puVar1)
        {
            piVar11 = (int32_t *)(puVar1 + -0xf);
            if (iVar13 == puVar1[-0xe]) {
                LOCK();
                *piVar11 = *piVar11 + 1;
                UNLOCK();
                if (piVar11 != (int32_t *)0x0) {
                    iVar7 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                    if (puVar1[-4] == *(int64_t *)(iVar7 + 0x4a8)) {
                        func_0xffffffff811545a0(0xffffffffc0206338, 0x13c);
code_r0xffffffffc020202d:
                        iVar13 = -0xe;
                    } else {
                        LOCK();
                        iVar6 = *(int32_t *)(puVar1 + -0xc);
                        if (iVar6 == 0) {
                            *(int32_t *)(puVar1 + -0xc) = 1;
                            iVar6 = 0;
                        }
                        UNLOCK();
                        iVar13 = -0x10;
                        if (iVar6 == 0) {
                            uVar15 = *(uint64_t *)(arg1 + 8);
                            iVar14 = puVar1[-1];
                            puVar8 = (uint64_t *)func_0xffffffff812f84e0(*(undefined8 *)(iVar7 + 0x4a8), uVar15);
                            if (((puVar8 != (uint64_t *)0x0) && (*puVar8 <= uVar15)) &&
                               (puVar8[0xf] == 0xffffffffc02041e0)) {
                                uVar15 = uVar15 + 0x1000;
                                iVar14 = iVar14 + -1;
                            }
                            uVar9 = puVar1[-1] * 0x1000 + -1 + *(int64_t *)(arg1 + 8);
                            puVar8 = (uint64_t *)
                                     func_0xffffffff812f84e0
                                               (*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), uVar9);
                            if (((puVar8 != (uint64_t *)0x0) && (*puVar8 <= uVar9)) &&
                               (puVar8[0xf] == 0xffffffffc02041e0)) {
                                iVar14 = iVar14 + -1;
                            }
                            iVar13 = 0;
                            if (iVar14 != 0) {
                                iVar14 = iVar14 << 0xc;
                                uVar9 = func_0xffffffff812cffe0(0, uVar15, iVar14, 3, 0x100001, 0);
                                uVar10 = 0x7ffffffff000;
                                if (((**(uint64_t **)(in_GS_OFFSET + 0x31f80) & 0x20000000) != 0) &&
                                   (uVar10 = 0xffffe000,
                                   (*(uint8_t *)((int64_t)*(uint64_t **)(in_GS_OFFSET + 0x31f80) + 0x4d3) & 8) != 0)) {
                                    uVar10 = 0xc0000000;
                                }
                                if (uVar10 <= uVar9) {
                                    func_0xffffffff811545a0(0xffffffffc0206378, 0x158);
                                    goto code_r0xffffffffc020202d;
                                }
                                func_0xffffffff81d0f850
                                          (*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
                                puVar8 = (uint64_t *)
                                         func_0xffffffff812f84e0
                                                   (*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), 
                                                    uVar15);
                                if ((puVar8 != (uint64_t *)0x0) && (uVar15 < *puVar8)) {
                                    puVar8 = (uint64_t *)0x0;
                                }
                                puVar8[4] = puVar8[4] | 0x4060000;
                                puVar8[0xf] = 0xffffffffc02041e0;
                                puVar8[0x12] = (uint64_t)piVar11;
                                iVar7 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                                *(int32_t *)(iVar7 + 0xe8) = *(int32_t *)(iVar7 + 0xe8) + 1;
                                func_0xffffffff811483d0();
                                iVar7 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                                uVar2 = *(undefined8 *)(iVar7 + 0x4a8);
                                puVar1[-10] = puVar8;
                                puVar1[-0xb] = uVar2;
                                uVar2 = *(undefined8 *)(arg1 + 8);
                                puVar1[-8] = uVar15;
                                puVar1[-9] = uVar2;
                                puVar1[-7] = iVar14;
                                iVar6 = func_0xffffffff812f24b0(puVar8[2], uVar15, iVar14, sym.fmmap_apply_pte, puVar8);
                                iVar13 = (int64_t)iVar6;
                                if (iVar13 == 0) {
                                    puVar3 = *(undefined8 **)0xffffffffc0204270;
                                    goto joined_r0xffffffffc0201fc3;
                                }
                                func_0xffffffff811545a0(0xffffffffc02063a8, 0x176, iVar13);
                            }
                        }
                    }
                    LOCK();
                    iVar6 = *piVar11;
                    *piVar11 = *piVar11 + -1;
                    UNLOCK();
                    if (iVar6 == 1) {
                        (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar11);
                        sym.put_reg_node_pages(piVar11);
                        func_0xffffffff812cf8c0(piVar11);
                    }
                    goto code_r0xffffffffc0201db6;
                }
                iVar13 = *(int64_t *)arg1;
                break;
            }
        }
        func_0xffffffff811545a0(0xffffffffc0206300, 0x136, iVar13);
        func_0xffffffff81d0db90(0xffffffffc0204280);
    }
    return -0xe;
joined_r0xffffffffc0201fc3:
    if (puVar3 == (undefined8 *)0xffffffffc0204270) {
        puVar12 = (undefined8 *)0x0;
code_r0xffffffffc0201fe1:
        piVar4 = (int64_t *)puVar12[0xc];
        puVar3 = puVar1 + -6;
        cVar5 = func_0xffffffff81729e20(puVar3, piVar4);
        if (cVar5 != '\0') {
            puVar12[0xc] = puVar3;
            puVar1[-5] = piVar4;
            puVar1[-6] = puVar12 + 0xb;
            *piVar4 = (int64_t)puVar3;
        }
code_r0xffffffffc0201db6:
        func_0xffffffff81d0db90(0xffffffffc0204280);
        return iVar13;
    }
    puVar12 = puVar3 + -9;
    if ((*(uint64_t *)(iVar7 + 0x560) & 0xffffffffffff) == puVar3[6]) goto code_r0xffffffffc0201fe1;
    puVar3 = (undefined8 *)*puVar3;
    goto joined_r0xffffffffc0201fc3;
}

===== fmmap_tg_cleanup_mapper (0xffffffffc0202100) body=0xffffffffc0202106 =====

void fcn.ffffffffc0202106(int64_t arg1, int64_t arg2)
{
    int64_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    code *pcVar4;
    int64_t *piVar5;
    char cVar6;
    int64_t *piVar7;
    int64_t var_48h;
    
    piVar7 = (int64_t *)**(int64_t **)(arg1 + 0x58);
    piVar1 = *(int64_t **)(arg1 + 0x58);
    while( true ) {
        piVar5 = piVar7;
        if (piVar1 == (int64_t *)(arg1 + 0x58)) {
            return;
        }
        piVar7 = piVar1 + -9;
        if (piVar1[-5] != arg2) break;
        func_0xffffffff81d0f850(piVar1[-5] + 0xb0);
        *(undefined8 *)(piVar1[-4] + 0x90) = 0;
        *(int32_t *)(piVar1[-5] + 0xe8) = *(int32_t *)(piVar1[-5] + 0xe8) + 1;
        func_0xffffffff811483d0();
        piVar1[-5] = 0;
        piVar1[-4] = 0;
        piVar1[-3] = 0;
        piVar1[-2] = 0;
        piVar1[-1] = 0;
        cVar6 = func_0xffffffff81729ec0(piVar1);
        if (cVar6 != '\0') {
            iVar2 = *piVar1;
            piVar3 = (int64_t *)piVar1[1];
            *(int64_t **)(iVar2 + 8) = piVar3;
            *piVar3 = iVar2;
        }
        *piVar1 = (int64_t)piVar1;
        piVar1[1] = (int64_t)piVar1;
        *(undefined4 *)(piVar1 + -6) = 0;
        LOCK();
        iVar2 = *piVar7;
        *(int32_t *)piVar7 = (int32_t)*piVar7 + -1;
        UNLOCK();
        if ((int32_t)iVar2 == 1) {
            (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar7);
            sym.put_reg_node_pages(piVar7);
            func_0xffffffff812cf8c0(piVar7);
        }
        piVar7 = (int64_t *)*piVar5;
        piVar1 = piVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

===== fmmap_tg_cleanup_reg (0xffffffffc0202280) body=0xffffffffc0202286 =====

void fcn.ffffffffc0202286(int64_t arg1, int64_t arg2)
{
    int64_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    int64_t *piVar4;
    char cVar5;
    int64_t *piVar6;
    int64_t var_78h;
    
    piVar6 = (int64_t *)**(int64_t **)(arg1 + 8);
    piVar1 = *(int64_t **)(arg1 + 8);
    while (piVar4 = piVar6, piVar1 != (int64_t *)(arg1 + 8)) {
        piVar6 = piVar1 + -0xf;
        if ((piVar1[-4] == arg2) || (piVar1[-0xb] == arg2)) {
            piVar1[-4] = 0;
            cVar5 = func_0xffffffff81729ec0(piVar1);
            if (cVar5 != '\0') {
                iVar2 = *piVar1;
                piVar3 = (int64_t *)piVar1[1];
                *(int64_t **)(iVar2 + 8) = piVar3;
                *piVar3 = iVar2;
            }
            *piVar1 = (int64_t)piVar1;
            piVar1[1] = (int64_t)piVar1;
            LOCK();
            iVar2 = *piVar6;
            *(int32_t *)piVar6 = (int32_t)*piVar6 + -1;
            UNLOCK();
            if ((int32_t)iVar2 == 1) {
                (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar6);
                sym.put_reg_node_pages(piVar6);
                func_0xffffffff812cf8c0(piVar6);
            }
        }
        piVar6 = (int64_t *)*piVar4;
        piVar1 = piVar4;
    }
    return;
}

===== fmmap_mmu_invalidate_range_start (0xffffffffc0202350) body=0xffffffffc0202356 =====

undefined8 fcn.ffffffffc0202356(undefined8 placeholder_0, int64_t arg2)
{
    int32_t *piVar1;
    int32_t iVar2;
    int32_t *piVar3;
    int64_t *piVar4;
    char cVar5;
    int64_t iVar6;
    
    iVar6 = func_0xffffffff812f84e0(*(undefined8 *)arg2, *(undefined8 *)(arg2 + 8));
    if ((((iVar6 != 0) && (*(int32_t *)(arg2 + 0x1c) == 0)) && (*(int64_t *)(iVar6 + 0x78) == -0x3fdfbe20)) &&
       (piVar3 = *(int32_t **)(iVar6 + 0x90), piVar3 != (int32_t *)0x0)) {
        *(undefined8 *)(iVar6 + 0x90) = 0;
        piVar1 = piVar3 + 0x12;
        piVar3[8] = 0;
        piVar3[9] = 0;
        piVar3[10] = 0;
        piVar3[0xb] = 0;
        piVar3[0xc] = 0;
        piVar3[0xd] = 0;
        piVar3[0xe] = 0;
        piVar3[0xf] = 0;
        piVar3[0x10] = 0;
        piVar3[0x11] = 0;
        cVar5 = func_0xffffffff81729ec0(piVar1);
        if (cVar5 != '\0') {
            iVar6 = *(int64_t *)(piVar3 + 0x12);
            piVar4 = *(int64_t **)(piVar3 + 0x14);
            *(int64_t **)(iVar6 + 8) = piVar4;
            *piVar4 = iVar6;
        }
        *(int32_t **)(piVar3 + 0x12) = piVar1;
        *(int32_t **)(piVar3 + 0x14) = piVar1;
        piVar3[6] = 0;
        LOCK();
        iVar2 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar3);
            sym.put_reg_node_pages(piVar3);
            func_0xffffffff812cf8c0(piVar3);
        }
    }
    return 0;
}

===== fmmap_unregister_node (0xffffffffc0202430) body=0xffffffffc0202436 =====

undefined8 fcn.ffffffffc0202436(int64_t arg1, int64_t arg_8h, int64_t arg_58h, int64_t arg_78h, int64_t arg_80h)
{
    int64_t *piVar1;
    int64_t *piVar2;
    char cVar3;
    int64_t iVar4;
    int64_t *piVar5;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    iVar4 = sym.find_tg_by_mmid(arg1);
    piVar5 = (int64_t *)**(int64_t **)(iVar4 + 8);
    piVar1 = *(int64_t **)(iVar4 + 8);
    do {
        piVar2 = piVar5;
        if (piVar1 == (int64_t *)(iVar4 + 8)) {
code_r0xffffffffc02024cd:
            func_0xffffffff81d0db90(0xffffffffc0204280);
            return 0;
        }
        piVar5 = piVar1 + -0xf;
        if (piVar1[-0xe] == arg1) {
            piVar1[-4] = 0;
            cVar3 = func_0xffffffff81729ec0(piVar1);
            if (cVar3 != '\0') {
                iVar4 = *piVar1;
                piVar2 = (int64_t *)piVar1[1];
                *(int64_t **)(iVar4 + 8) = piVar2;
                *piVar2 = iVar4;
            }
            *piVar1 = (int64_t)piVar1;
            piVar1[1] = (int64_t)piVar1;
            LOCK();
            iVar4 = *piVar5;
            *(int32_t *)piVar5 = (int32_t)*piVar5 + -1;
            UNLOCK();
            if ((int32_t)iVar4 == 1) {
                (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar5);
                sym.put_reg_node_pages(piVar5);
                func_0xffffffff812cf8c0(piVar5);
            }
            goto code_r0xffffffffc02024cd;
        }
        piVar5 = (int64_t *)*piVar2;
        piVar1 = piVar2;
    } while( true );
}

===== fmmap_unmap_node (0xffffffffc0202510) body=0xffffffffc0202516 =====

int64_t fcn.ffffffffc0202516(int64_t arg1)
{
    undefined8 *puVar1;
    int64_t *piVar2;
    uint64_t uVar3;
    int64_t iVar4;
    int64_t *piVar5;
    code *pcVar6;
    char cVar7;
    int32_t iVar8;
    uint64_t *puVar9;
    int64_t *piVar10;
    int64_t iVar11;
    int64_t in_GS_OFFSET;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    for (puVar1 = *(undefined8 **)0xffffffffc0204270; puVar1 != (undefined8 *)0xffffffffc0204270;
        puVar1 = (undefined8 *)*puVar1) {
        if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) == puVar1[6]) {
            if (puVar1 != (undefined8 *)0x48) {
                piVar2 = (int64_t *)puVar1[2];
                goto joined_r0xffffffffc0202593;
            }
            break;
        }
    }
code_r0xffffffffc02027b9:
    func_0xffffffff811545a0(0xffffffffc0206408, 0x194, arg1);
code_r0xffffffffc0202786:
    iVar11 = -0xe;
code_r0xffffffffc02026f3:
    func_0xffffffff81d0db90(0xffffffffc0204280);
    return iVar11;
joined_r0xffffffffc0202593:
    if (puVar1 + 2 == piVar2) goto code_r0xffffffffc02027b9;
    piVar10 = piVar2 + -9;
    if (arg1 == piVar2[-3]) {
        if (piVar10 != (int64_t *)0x0) {
            func_0xffffffff81d0f850(*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
            uVar3 = piVar2[-2];
            iVar11 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
            puVar9 = (uint64_t *)func_0xffffffff812f84e0(*(undefined8 *)(iVar11 + 0x4a8), uVar3);
            if ((puVar9 == (uint64_t *)0x0) || (uVar3 < *puVar9)) {
                iVar11 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                *(int32_t *)(iVar11 + 0xe8) = *(int32_t *)(iVar11 + 0xe8) + 1;
                func_0xffffffff811483d0(iVar11 + 0xb0);
                func_0xffffffff811545a0(0xffffffffc0206440, 0x19c, piVar2[-2]);
                goto code_r0xffffffffc0202786;
            }
            if ((int64_t *)puVar9[0x12] != piVar10) {
    // WARNING: Does not return
                pcVar6 = (code *)invalidInstructionException();
                (*pcVar6)();
            }
            puVar9[0x12] = 0;
            iVar11 = *(int64_t *)(iVar11 + 0x4a8);
            *(int32_t *)(iVar11 + 0xe8) = *(int32_t *)(iVar11 + 0xe8) + 1;
            func_0xffffffff811483d0(iVar11 + 0xb0);
            iVar8 = func_0xffffffff812fb5f0(piVar2[-2], piVar2[-1]);
            iVar11 = (int64_t)iVar8;
            if (iVar11 != 0) {
                func_0xffffffff811545a0(0xffffffffc0206470, 0x1a7);
            }
            piVar2[-5] = 0;
            piVar2[-4] = 0;
            piVar2[-3] = 0;
            piVar2[-2] = 0;
            piVar2[-1] = 0;
            cVar7 = func_0xffffffff81729ec0(piVar2);
            if (cVar7 != '\0') {
                iVar4 = *piVar2;
                piVar5 = (int64_t *)piVar2[1];
                *(int64_t **)(iVar4 + 8) = piVar5;
                *piVar5 = iVar4;
            }
            *piVar2 = (int64_t)piVar2;
            piVar2[1] = (int64_t)piVar2;
            *(undefined4 *)(piVar2 + -6) = 0;
            LOCK();
            iVar4 = *piVar10;
            *(int32_t *)piVar10 = (int32_t)*piVar10 + -1;
            UNLOCK();
            if ((int32_t)iVar4 == 1) {
                (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar10);
                sym.put_reg_node_pages(piVar10);
                func_0xffffffff812cf8c0(piVar10);
            }
            goto code_r0xffffffffc02026f3;
        }
        goto code_r0xffffffffc02027b9;
    }
    piVar2 = (int64_t *)*piVar2;
    goto joined_r0xffffffffc0202593;
}

===== fmmap_ioctl (0xffffffffc02027d0) body=0xffffffffc02027d6 =====

// WARNING: Control flow encountered bad instruction data
// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

undefined8 fcn.ffffffffc02027d6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    int32_t *piVar1;
    int32_t iVar2;
    char cVar3;
    int64_t iVar4;
    undefined8 uVar5;
    uint32_t uVar6;
    int64_t *piVar7;
    int64_t *piVar8;
    int64_t *piVar9;
    int64_t *piVar10;
    int64_t in_GS_OFFSET;
    int64_t var_50h;
    int64_t var_40h;
    int64_t var_38h;
    int64_t var_27h;
    int64_t var_18h;
    
    piVar7 = &var_50h;
    piVar8 = &var_50h;
    piVar9 = &var_50h;
    piVar10 = &var_50h;
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    if (*(int64_t *)(*(int64_t *)(arg1 + 200) + 0x70) != *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560)) {
        uVar5 = 0xffffffffffffffea;
        piVar10 = (int64_t *)arg1;
        goto code_r0xffffffffc020287f;
    }
    uVar6 = (uint32_t)arg2;
    if (uVar6 == 0x6d02) {
        iVar4 = func_0xffffffff81715de0(&var_50h, arg3, 0x10);
        if (iVar4 == 0) {
            uVar5 = sym.fmmap_remap_node.constprop.0();
            goto code_r0xffffffffc020287f;
        }
    } else if (uVar6 < 0x6d03) {
        if (uVar6 == 0x6d00) {
            piVar9 = &var_40h;
            iVar4 = func_0xffffffff81715de0(piVar9, arg3, 0x28);
            if (iVar4 == 0) {
                uVar5 = sym.fmmap_register_node(arg3, var_38h, (char)var_27h != '\0');
                piVar10 = (int64_t *)arg3;
                goto code_r0xffffffffc020287f;
            }
        } else {
            if (uVar6 != 0x6d01) goto code_r0xffffffffc0202878;
            iVar4 = func_0xffffffff81715de0(&var_50h, arg3, 8);
            piVar9 = piVar7;
            if (iVar4 == 0) {
                uVar5 = sym.fmmap_unregister_node();
                piVar10 = (int64_t *)var_50h;
                goto code_r0xffffffffc020287f;
            }
        }
    } else {
        if (uVar6 != 0x6d03) {
code_r0xffffffffc0202878:
            uVar5 = 0xfffffffffffffdfd;
            piVar10 = (int64_t *)arg1;
            goto code_r0xffffffffc020287f;
        }
        iVar4 = func_0xffffffff81715de0(&var_50h, arg3, 8);
        piVar9 = piVar8;
        if (iVar4 == 0) {
            uVar5 = sym.fmmap_unmap_node();
            piVar10 = (int64_t *)var_50h;
            goto code_r0xffffffffc020287f;
        }
    }
    uVar5 = 0xfffffffffffffff2;
    piVar10 = piVar9;
code_r0xffffffffc020287f:
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    func_0xffffffff81d051b0();
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    sym.fmmap_tg_cleanup_mapper(piVar10, piVar10[8]);
    iVar4 = piVar10[0xd];
    if (iVar4 != 0) {
        sym.fmmap_tg_cleanup_reg(iVar4, piVar10[8]);
        LOCK();
        piVar1 = (int32_t *)(iVar4 + 4);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            func_0xffffffff812cf8c0(iVar4);
        }
    }
    piVar9 = piVar10 + 9;
    cVar3 = func_0xffffffff81729ec0(piVar9);
    if (cVar3 != '\0') {
        iVar4 = piVar10[9];
        piVar7 = (int64_t *)piVar10[10];
        *(int64_t **)(iVar4 + 8) = piVar7;
        *piVar7 = iVar4;
    }
    iVar4 = piVar10[0xe];
    piVar10[9] = (int64_t)piVar9;
    piVar10[10] = (int64_t)piVar9;
    LOCK();
    piVar1 = (int32_t *)(iVar4 + 0x28);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
        func_0xffffffff810db5c0();
    } else if (iVar2 < 1) {
        func_0xffffffff817159d0(iVar4 + 0x28, 3);
    }
    func_0xffffffff81336b00(piVar10 + 1, piVar10[8]);
    func_0xffffffff810db3f0(piVar10[8]);
    func_0xffffffff812cf8c0(piVar10);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

===== fmmap_do_release (0xffffffffc0202900) body=0xffffffffc0202906 =====

// WARNING: Control flow encountered bad instruction data
// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

void fcn.ffffffffc0202906(int64_t arg1)
{
    int32_t *piVar1;
    int32_t iVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t *piVar5;
    char cVar6;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    sym.fmmap_tg_cleanup_mapper(arg1, *(undefined8 *)(arg1 + 0x40));
    iVar3 = *(int64_t *)(arg1 + 0x68);
    if (iVar3 != 0) {
        sym.fmmap_tg_cleanup_reg(iVar3, *(undefined8 *)(arg1 + 0x40));
        LOCK();
        piVar1 = (int32_t *)(iVar3 + 4);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            func_0xffffffff812cf8c0(iVar3);
        }
    }
    iVar3 = arg1 + 0x48;
    cVar6 = func_0xffffffff81729ec0(iVar3);
    if (cVar6 != '\0') {
        iVar4 = *(int64_t *)(arg1 + 0x48);
        piVar5 = *(int64_t **)(arg1 + 0x50);
        *(int64_t **)(iVar4 + 8) = piVar5;
        *piVar5 = iVar4;
    }
    iVar4 = *(int64_t *)(arg1 + 0x70);
    *(int64_t *)(arg1 + 0x48) = iVar3;
    *(int64_t *)(arg1 + 0x50) = iVar3;
    LOCK();
    piVar1 = (int32_t *)(iVar4 + 0x28);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
        func_0xffffffff810db5c0();
    } else if (iVar2 < 1) {
        func_0xffffffff817159d0(iVar4 + 0x28, 3);
    }
    func_0xffffffff81336b00(arg1 + 8, *(undefined8 *)(arg1 + 0x40));
    func_0xffffffff810db3f0(*(undefined8 *)(arg1 + 0x40));
    func_0xffffffff812cf8c0(arg1);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

===== fmmap_release (0xffffffffc02029e0) body=0xffffffffc02029e6 =====

undefined8 fcn.ffffffffc02029e6(undefined8 placeholder_0, int64_t arg2)
{
    int32_t iVar1;
    int32_t *piVar2;
    
    piVar2 = *(int32_t **)(arg2 + 200);
    func_0xffffffff81183540(obj.__this_module);
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) {
        return 0;
    }
    sym.fmmap_do_release(piVar2);
    return 0;
}

===== fmmap_exit (0xffffffffc0202a20) body=0xffffffffc0202a20 =====

// WARNING: Control flow encountered bad instruction data

void sym.fmmap_exit(void)
{
    func_0xffffffff8182cca0(0xffffffffc0204060);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}
