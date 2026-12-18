[2K===fmmap_reg_ops 0xffffffffc0201006===

undefined8 fcn.ffffffffc0201006(int64_t arg1)
{
    _data.ffffffffc0204260 = arg1;
    return 1;
}
===find_tg_by_mmid 0xffffffffc0201026===

int64_t fcn.ffffffffc0201026(unsigned long arg1)
{
    code *pcVar1;
    int32_t *piVar2;
    int64_t iVar3;
    code *pcVar4;
    code *pcVar5;
    int64_t in_GS_OFFSET;
    
    pcVar4 = _data.ffffffffc0204270 + -0x48;
    pcVar5 = pcVar4;
    if (_data.ffffffffc0204270 != data.ffffffffc0204270) {
        do {
            if (*(uint64_t *)(pcVar5 + 0x78) ==
                (*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff)) {
                if (*(int64_t *)(pcVar5 + 0x68) != 0) {
                    return *(int64_t *)(pcVar5 + 0x68);
                }
                break;
            }
            pcVar1 = pcVar5 + 0x48;
            pcVar5 = *(code **)pcVar1 + -0x48;
        } while (*(code **)pcVar1 != data.ffffffffc0204270);
        do {
            if (*(uint64_t *)(pcVar4 + 0x78) == (arg1 & 0xffffffffffff)) {
                iVar3 = *(int64_t *)(pcVar4 + 0x68);
                *(int64_t *)(pcVar5 + 0x68) = iVar3;
                LOCK();
                piVar2 = (int32_t *)(iVar3 + 4);
                *piVar2 = *piVar2 + 1;
                UNLOCK();
                return *(int64_t *)(pcVar5 + 0x68);
            }
            pcVar1 = pcVar4 + 0x48;
            pcVar4 = *(code **)pcVar1 + -0x48;
        } while (*(code **)pcVar1 != data.ffffffffc0204270);
    }
    return 0;
}
===fmmap_may_split 0xffffffffc02010c6===

undefined8 fcn.ffffffffc02010c6(void)
{
    return 0xffffffea;
}
===vmm_default_unreg 0xffffffffc02010d6===

undefined8 fcn.ffffffffc02010d6(int64_t arg1)
{
    func_0xffffffff81cdb5b0("", *(undefined2 *)(arg1 + 0xe));
    return 0;
}
===vmm_default_reg 0xffffffffc02010f6===

uint64_t fcn.ffffffffc02010f6(void)
{
    uint64_t uVar1;
    int64_t iVar2;
    int64_t in_GS_OFFSET;
    
    uVar1 = *(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560);
    iVar2 = func_0xffffffff81cdb6f0("", 0, 0xffff, 0xcc0);
    if (-1 < (int32_t)iVar2) {
        return iVar2 << 0x30 | uVar1 & 0xffffffffffff;
    }
    return (int64_t)(int32_t)iVar2;
}
===fmmap_find_special_page 0xffffffffc0201146===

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
        func_0xffffffff811545a0(data.ffffffffc0206190, 0x104);
    }
    return 0;
}
===find_or_create_self_tg 0xffffffffc0201196===

void fcn.ffffffffc0201196(void)
{
    code *pcVar1;
    int64_t iVar2;
    code *pcVar3;
    int64_t in_GS_OFFSET;
    
    pcVar1 = _data.ffffffffc0204270;
    if (_data.ffffffffc0204270 != data.ffffffffc0204270) {
        do {
            pcVar3 = pcVar1 + -0x48;
            if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) ==
                *(uint64_t *)(pcVar1 + 0x30)) {
                if ((pcVar3 != (code *)0x0) && (*(int64_t *)(pcVar1 + 0x20) != 0)) {
                    return;
                }
                goto code_r0xffffffffc02011ee;
            }
            pcVar1 = *(code **)pcVar1;
        } while (pcVar1 != data.ffffffffc0204270);
    }
    pcVar3 = (code *)0x0;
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
    *(int64_t *)(pcVar3 + 0x68) = iVar2;
    return;
}
===fmmap_open 0xffffffffc0201226===

undefined8 fcn.ffffffffc0201226(undefined8 placeholder_0, int64_t arg2, int64_t arg_c8h)
{
    code *pcVar1;
    uint32_t *puVar2;
    int32_t *piVar3;
    uint32_t uVar4;
    code *pcVar5;
    int64_t iVar6;
    char cVar7;
    int32_t iVar8;
    code *pcVar9;
    undefined8 uVar10;
    int64_t in_GS_OFFSET;
    
    func_0xffffffff81d0ec10(data.ffffffffc0204280);
    pcVar5 = _data.ffffffffc0204270;
    if (_data.ffffffffc0204270 != data.ffffffffc0204270) {
        do {
            pcVar9 = pcVar5 + -0x48;
            if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) ==
                *(uint64_t *)(pcVar5 + 0x30)) {
                if (pcVar9 != (code *)0x0) goto code_r0xffffffffc020128c;
                break;
            }
            pcVar5 = *(code **)pcVar5;
        } while (pcVar5 != data.ffffffffc0204270);
    }
    pcVar9 = (code *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd8, 0xdc0, 0x80);
    if (pcVar9 == (code *)0x0) {
        func_0xffffffff81d0db90(data.ffffffffc0204280);
        uVar10 = 0xfffffff4;
    } else {
        iVar6 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
        LOCK();
        piVar3 = (int32_t *)(*(int64_t *)(iVar6 + 0x4a8) + 0x8c);
        *piVar3 = *piVar3 + 1;
        UNLOCK();
        *(int64_t *)(pcVar9 + 0x40) = *(int64_t *)(iVar6 + 0x4a8);
        *(code **)(pcVar9 + 0x18) = data.ffffffffc02042a0;
        iVar8 = func_0xffffffff81337040(pcVar9 + 8, *(undefined8 *)(iVar6 + 0x4a8));
        pcVar5 = _data.ffffffffc0204278;
        if (iVar8 == 0) {
            *(uint64_t *)(pcVar9 + 0x78) = *(uint64_t *)(iVar6 + 0x560) & 0xffffffffffff;
            pcVar1 = pcVar9 + 0x48;
            cVar7 = func_0xffffffff81729e20(pcVar1, pcVar5, data.ffffffffc0204270);
            if (cVar7 != '\0') {
                _data.ffffffffc0204278 = pcVar1;
                *(code **)(pcVar9 + 0x48) = data.ffffffffc0204270;
                *(code **)(pcVar9 + 0x50) = pcVar5;
                *(code **)pcVar5 = pcVar1;
            }
            *(code **)(pcVar9 + 0x58) = pcVar9 + 0x58;
            *(code **)(pcVar9 + 0x60) = pcVar9 + 0x58;
            iVar6 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560);
            *(int64_t *)(pcVar9 + 0x70) = iVar6;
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
            *(code **)(arg2 + 200) = pcVar9;
code_r0xffffffffc020128c:
            func_0xffffffff811841f0(__this_module);
            LOCK();
            *(int32_t *)pcVar9 = *(int32_t *)pcVar9 + 1;
            UNLOCK();
            func_0xffffffff81d0db90(data.ffffffffc0204280);
            uVar10 = 0;
        } else {
            func_0xffffffff81d0db90(data.ffffffffc0204280);
            func_0xffffffff812dc810(pcVar9);
            uVar10 = 0xfffffff2;
        }
    }
    return uVar10;
}
===fmmap_apply_pte 0xffffffffc02013f6===

undefined8 fcn.ffffffffc02013f6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    int64_t iVar1;
    uint64_t uVar2;
    uint64_t uVar3;
    uint64_t uVar4;
    
    iVar1 = *(int64_t *)(arg3 + 0x90);
    uVar3 = arg2 - *(int64_t *)(iVar1 + 0x30);
    if (((int64_t)uVar3 < 0) || ((uVar3 & 0xfff) != 0)) {
        func_0xffffffff811545a0(data.ffffffffc0206190, 0xd3);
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
        func_0xffffffff811545a0(data.ffffffffc02061b0, 0xd8);
    }
    return 0xfffffff2;
}
===fmmap_register_node 0xffffffffc02014c6===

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
                    func_0xffffffff811545a0(data.ffffffffc0206258, 0x229, uVar2, iVar5);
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
            iVar7 = (*(code *)*_data.ffffffffc0204260)(piVar6);
            *(int64_t *)(piVar6 + 2) = iVar7;
            if (iVar7 < 0) {
                func_0xffffffff811545a0(data.ffffffffc02062a0, 0x239);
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
                    func_0xffffffff81d0ec10(data.ffffffffc0204280);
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
                    func_0xffffffff81d0db90(data.ffffffffc0204280);
                    func_0xffffffff812cf8c0(var_90h);
                    func_0xffffffff812cf8c0(var_98h);
                    iVar5 = 0;
                    goto code_r0xffffffffc0201736;
                }
                (*(code *)_data.ffffffffc0204260[1])(piVar6);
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
                    func_0xffffffff811545a0(data.ffffffffc02061e0, 0x1d0);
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
            func_0xffffffff811545a0(data.ffffffffc0206218, 0x216, uVar11, arg2, iVar10);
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
===put_reg_node_pages 0xffffffffc0201c26===

void fcn.ffffffffc0201c26(unsigned long arg1, unsigned long arg_70h)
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
===fmmap_remap_node 0xffffffffc0201ce6===

int64_t fcn.ffffffffc0201ce6
                  (int64_t arg1, int64_t arg_8h, int64_t arg_48h, int64_t arg_58h, int64_t arg_60h,
                  unsigned long arg_78h)
{
    undefined8 *puVar1;
    undefined8 *puVar2;
    undefined8 uVar3;
    code *pcVar4;
    int64_t *piVar5;
    char cVar6;
    int32_t iVar7;
    int64_t iVar8;
    uint64_t *puVar9;
    uint64_t uVar10;
    uint64_t uVar11;
    int32_t *arg1_00;
    code *pcVar12;
    int64_t iVar13;
    int64_t iVar14;
    uint64_t uVar15;
    int64_t in_GS_OFFSET;
    int64_t var_38h;
    
    func_0xffffffff81d0ec10(data.ffffffffc0204280);
    iVar8 = sym.find_tg_by_mmid(*(int64_t *)arg1);
    if (iVar8 == 0) {
        func_0xffffffff811545a0(data.ffffffffc02062c8, 0x12f, *(undefined8 *)arg1);
        func_0xffffffff81d0db90(data.ffffffffc0204280);
    } else {
        iVar13 = *(int64_t *)arg1;
        for (puVar2 = *(undefined8 **)(iVar8 + 8); (undefined8 *)(iVar8 + 8) != puVar2; puVar2 = (undefined8 *)*puVar2)
        {
            arg1_00 = (int32_t *)(puVar2 + -0xf);
            if (iVar13 == puVar2[-0xe]) {
                LOCK();
                *arg1_00 = *arg1_00 + 1;
                UNLOCK();
                if (arg1_00 != (int32_t *)0x0) {
                    iVar8 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                    if (puVar2[-4] == *(int64_t *)(iVar8 + 0x4a8)) {
                        func_0xffffffff811545a0(data.ffffffffc0206338, 0x13c);
code_r0xffffffffc020202d:
                        iVar13 = -0xe;
                    } else {
                        LOCK();
                        iVar7 = *(int32_t *)(puVar2 + -0xc);
                        if (iVar7 == 0) {
                            *(int32_t *)(puVar2 + -0xc) = 1;
                            iVar7 = 0;
                        }
                        UNLOCK();
                        iVar13 = -0x10;
                        if (iVar7 == 0) {
                            uVar15 = *(uint64_t *)(arg1 + 8);
                            iVar14 = puVar2[-1];
                            puVar9 = (uint64_t *)func_0xffffffff812f84e0(*(undefined8 *)(iVar8 + 0x4a8), uVar15);
                            if (((puVar9 != (uint64_t *)0x0) && (*puVar9 <= uVar15)) &&
                               ((code *)puVar9[0xf] == data.ffffffffc02041e0)) {
                                uVar15 = uVar15 + 0x1000;
                                iVar14 = iVar14 + -1;
                            }
                            uVar10 = puVar2[-1] * 0x1000 + -1 + *(int64_t *)(arg1 + 8);
                            puVar9 = (uint64_t *)
                                     func_0xffffffff812f84e0
                                               (*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), uVar10);
                            if (((puVar9 != (uint64_t *)0x0) && (*puVar9 <= uVar10)) &&
                               ((code *)puVar9[0xf] == data.ffffffffc02041e0)) {
                                iVar14 = iVar14 + -1;
                            }
                            iVar13 = 0;
                            if (iVar14 != 0) {
                                iVar14 = iVar14 << 0xc;
                                uVar10 = func_0xffffffff812cffe0(0, uVar15, iVar14, 3, 0x100001, 0);
                                uVar11 = 0x7ffffffff000;
                                if (((**(uint64_t **)(in_GS_OFFSET + 0x31f80) & 0x20000000) != 0) &&
                                   (uVar11 = 0xffffe000,
                                   (*(uint8_t *)((int64_t)*(uint64_t **)(in_GS_OFFSET + 0x31f80) + 0x4d3) & 8) != 0)) {
                                    uVar11 = 0xc0000000;
                                }
                                if (uVar11 <= uVar10) {
                                    func_0xffffffff811545a0(data.ffffffffc0206378, 0x158);
                                    goto code_r0xffffffffc020202d;
                                }
                                func_0xffffffff81d0f850
                                          (*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
                                puVar9 = (uint64_t *)
                                         func_0xffffffff812f84e0
                                                   (*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), 
                                                    uVar15);
                                if ((puVar9 != (uint64_t *)0x0) && (uVar15 < *puVar9)) {
                                    puVar9 = (uint64_t *)0x0;
                                }
                                puVar9[4] = puVar9[4] | 0x4060000;
                                puVar9[0xf] = (uint64_t)data.ffffffffc02041e0;
                                puVar9[0x12] = (uint64_t)arg1_00;
                                iVar8 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                                *(int32_t *)(iVar8 + 0xe8) = *(int32_t *)(iVar8 + 0xe8) + 1;
                                func_0xffffffff811483d0();
                                iVar8 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                                uVar3 = *(undefined8 *)(iVar8 + 0x4a8);
                                puVar2[-10] = puVar9;
                                puVar2[-0xb] = uVar3;
                                uVar3 = *(undefined8 *)(arg1 + 8);
                                puVar2[-8] = uVar15;
                                puVar2[-9] = uVar3;
                                puVar2[-7] = iVar14;
                                iVar7 = func_0xffffffff812f24b0(puVar9[2], uVar15, iVar14, sym.fmmap_apply_pte, puVar9);
                                iVar13 = (int64_t)iVar7;
                                if (iVar13 == 0) {
                                    pcVar4 = _data.ffffffffc0204270;
                                    if (_data.ffffffffc0204270 == data.ffffffffc0204270) goto code_r0xffffffffc02020a5;
                                    goto code_r0xffffffffc0201fdb;
                                }
                                func_0xffffffff811545a0(data.ffffffffc02063a8, 0x176, iVar13);
                            }
                        }
                    }
                    LOCK();
                    iVar7 = *arg1_00;
                    *arg1_00 = *arg1_00 + -1;
                    UNLOCK();
                    if (iVar7 == 1) {
                        (**(code **)(_data.ffffffffc0204260 + 8))(arg1_00);
                        sym.put_reg_node_pages((int64_t)arg1_00);
                        func_0xffffffff812cf8c0(arg1_00);
                    }
                    goto code_r0xffffffffc0201db6;
                }
                iVar13 = *(int64_t *)arg1;
                break;
            }
        }
        func_0xffffffff811545a0(data.ffffffffc0206300, 0x136, iVar13);
        func_0xffffffff81d0db90(data.ffffffffc0204280);
    }
    return -0xe;
    while (pcVar4 = *(code **)pcVar4, pcVar4 != data.ffffffffc0204270) {
code_r0xffffffffc0201fdb:
        pcVar12 = pcVar4 + -0x48;
        if ((*(uint64_t *)(iVar8 + 0x560) & 0xffffffffffff) == *(uint64_t *)(pcVar4 + 0x30))
        goto code_r0xffffffffc0201fe1;
    }
code_r0xffffffffc02020a5:
    pcVar12 = (code *)0x0;
code_r0xffffffffc0201fe1:
    piVar5 = *(int64_t **)(pcVar12 + 0x60);
    puVar1 = puVar2 + -6;
    cVar6 = func_0xffffffff81729e20(puVar1, piVar5);
    if (cVar6 != '\0') {
        *(undefined8 **)(pcVar12 + 0x60) = puVar1;
        puVar2[-5] = piVar5;
        puVar2[-6] = pcVar12 + 0x58;
        *piVar5 = (int64_t)puVar1;
    }
code_r0xffffffffc0201db6:
    func_0xffffffff81d0db90(data.ffffffffc0204280);
    return iVar13;
}
===fmmap_tg_cleanup_mapper 0xffffffffc0202106===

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
            (**(code **)(_data.ffffffffc0204260 + 8))(piVar7);
            sym.put_reg_node_pages((int64_t)piVar7);
            func_0xffffffff812cf8c0(piVar7);
        }
        piVar7 = (int64_t *)*piVar5;
        piVar1 = piVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}
===fmmap_tg_cleanup_reg 0xffffffffc0202286===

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
                (**(code **)(_data.ffffffffc0204260 + 8))(piVar6);
                sym.put_reg_node_pages((int64_t)piVar6);
                func_0xffffffff812cf8c0(piVar6);
            }
        }
        piVar6 = (int64_t *)*piVar4;
        piVar1 = piVar4;
    }
    return;
}
===fmmap_mmu_invalidate_range_start 0xffffffffc0202356===

undefined8 fcn.ffffffffc0202356(undefined8 placeholder_0, int64_t arg2)
{
    int32_t *piVar1;
    int32_t iVar2;
    int32_t *arg1;
    int64_t *piVar3;
    char cVar4;
    int64_t iVar5;
    
    iVar5 = func_0xffffffff812f84e0(*(undefined8 *)arg2, *(undefined8 *)(arg2 + 8));
    if ((((iVar5 != 0) && (*(int32_t *)(arg2 + 0x1c) == 0)) && (*(code **)(iVar5 + 0x78) == data.ffffffffc02041e0)) &&
       (arg1 = *(int32_t **)(iVar5 + 0x90), arg1 != (int32_t *)0x0)) {
        *(undefined8 *)(iVar5 + 0x90) = 0;
        piVar1 = arg1 + 0x12;
        arg1[8] = 0;
        arg1[9] = 0;
        arg1[10] = 0;
        arg1[0xb] = 0;
        arg1[0xc] = 0;
        arg1[0xd] = 0;
        arg1[0xe] = 0;
        arg1[0xf] = 0;
        arg1[0x10] = 0;
        arg1[0x11] = 0;
        cVar4 = func_0xffffffff81729ec0(piVar1);
        if (cVar4 != '\0') {
            iVar5 = *(int64_t *)(arg1 + 0x12);
            piVar3 = *(int64_t **)(arg1 + 0x14);
            *(int64_t **)(iVar5 + 8) = piVar3;
            *piVar3 = iVar5;
        }
        *(int32_t **)(arg1 + 0x12) = piVar1;
        *(int32_t **)(arg1 + 0x14) = piVar1;
        arg1[6] = 0;
        LOCK();
        iVar2 = *arg1;
        *arg1 = *arg1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            (**(code **)(_data.ffffffffc0204260 + 8))(arg1);
            sym.put_reg_node_pages((int64_t)arg1);
            func_0xffffffff812cf8c0(arg1);
        }
    }
    return 0;
}
===fmmap_unregister_node 0xffffffffc0202436===

undefined8 fcn.ffffffffc0202436(int64_t arg1, unsigned long arg_8h, int64_t arg_58h, int64_t arg_78h, int64_t arg_80h)
{
    int64_t *piVar1;
    int64_t *piVar2;
    char cVar3;
    int64_t iVar4;
    int64_t *piVar5;
    
    func_0xffffffff81d0ec10(data.ffffffffc0204280);
    iVar4 = sym.find_tg_by_mmid(arg1);
    piVar5 = (int64_t *)**(int64_t **)(iVar4 + 8);
    piVar1 = *(int64_t **)(iVar4 + 8);
    do {
        piVar2 = piVar5;
        if (piVar1 == (int64_t *)(iVar4 + 8)) {
code_r0xffffffffc02024cd:
            func_0xffffffff81d0db90(data.ffffffffc0204280);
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
                (**(code **)(_data.ffffffffc0204260 + 8))(piVar5);
                sym.put_reg_node_pages((int64_t)piVar5);
                func_0xffffffff812cf8c0(piVar5);
            }
            goto code_r0xffffffffc02024cd;
        }
        piVar5 = (int64_t *)*piVar2;
        piVar1 = piVar2;
    } while( true );
}
===fmmap_unmap_node 0xffffffffc0202516===

int64_t fcn.ffffffffc0202510(int64_t arg1)
{
    code *pcVar1;
    uint64_t uVar2;
    int64_t iVar3;
    int64_t *piVar4;
    char cVar5;
    int32_t iVar6;
    uint64_t *puVar7;
    code *pcVar8;
    code *arg1_00;
    int64_t iVar9;
    int64_t in_GS_OFFSET;
    
    func_0xffffffff81d0ec10(data.ffffffffc0204280);
    pcVar8 = _data.ffffffffc0204270;
    if (_data.ffffffffc0204270 != data.ffffffffc0204270) {
        do {
            if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) ==
                *(uint64_t *)(pcVar8 + 0x30)) {
                if (pcVar8 != (code *)0x48) {
                    pcVar1 = *(code **)(pcVar8 + 0x10);
                    goto joined_r0xffffffffc0202593;
                }
                break;
            }
            pcVar8 = *(code **)pcVar8;
        } while (pcVar8 != data.ffffffffc0204270);
    }
code_r0xffffffffc02027b9:
    func_0xffffffff811545a0(data.ffffffffc0206408, 0x194, arg1);
code_r0xffffffffc0202786:
    iVar9 = -0xe;
code_r0xffffffffc02026f3:
    func_0xffffffff81d0db90(data.ffffffffc0204280);
    return iVar9;
joined_r0xffffffffc0202593:
    if (pcVar8 + 0x10 == pcVar1) goto code_r0xffffffffc02027b9;
    arg1_00 = pcVar1 + -0x48;
    if (arg1 == *(int64_t *)(pcVar1 + -0x18)) {
        if (arg1_00 != (code *)0x0) {
            func_0xffffffff81d0f850(*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
            uVar2 = *(uint64_t *)(pcVar1 + -0x10);
            iVar9 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
            puVar7 = (uint64_t *)func_0xffffffff812f84e0(*(undefined8 *)(iVar9 + 0x4a8), uVar2);
            if ((puVar7 == (uint64_t *)0x0) || (uVar2 < *puVar7)) {
                iVar9 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                *(int32_t *)(iVar9 + 0xe8) = *(int32_t *)(iVar9 + 0xe8) + 1;
                func_0xffffffff811483d0(iVar9 + 0xb0);
                func_0xffffffff811545a0(data.ffffffffc0206440, 0x19c, *(int64_t *)(pcVar1 + -0x10));
                goto code_r0xffffffffc0202786;
            }
            if ((code *)puVar7[0x12] != arg1_00) {
    // WARNING: Does not return
                pcVar8 = (code *)invalidInstructionException();
                (*pcVar8)();
            }
            puVar7[0x12] = 0;
            iVar9 = *(int64_t *)(iVar9 + 0x4a8);
            *(int32_t *)(iVar9 + 0xe8) = *(int32_t *)(iVar9 + 0xe8) + 1;
            func_0xffffffff811483d0(iVar9 + 0xb0);
            iVar6 = func_0xffffffff812fb5f0(*(int64_t *)(pcVar1 + -0x10), *(int64_t *)(pcVar1 + -8));
            iVar9 = (int64_t)iVar6;
            if (iVar9 != 0) {
                func_0xffffffff811545a0(data.ffffffffc0206470, 0x1a7);
            }
            *(int64_t *)(pcVar1 + -0x28) = 0;
            *(int64_t *)(pcVar1 + -0x20) = 0;
            *(int64_t *)(pcVar1 + -0x18) = 0;
            *(int64_t *)(pcVar1 + -0x10) = 0;
            *(int64_t *)(pcVar1 + -8) = 0;
            cVar5 = func_0xffffffff81729ec0(pcVar1);
            if (cVar5 != '\0') {
                iVar3 = *(int64_t *)pcVar1;
                piVar4 = *(int64_t **)(pcVar1 + 8);
                *(int64_t **)(iVar3 + 8) = piVar4;
                *piVar4 = iVar3;
            }
            *(code **)pcVar1 = pcVar1;
            *(code **)(pcVar1 + 8) = pcVar1;
            *(undefined4 *)(pcVar1 + -0x30) = 0;
            LOCK();
            iVar6 = *(int32_t *)arg1_00;
            *(int32_t *)arg1_00 = *(int32_t *)arg1_00 + -1;
            UNLOCK();
            if (iVar6 == 1) {
                (**(code **)(_data.ffffffffc0204260 + 8))(arg1_00);
                sym.put_reg_node_pages((int64_t)arg1_00);
                func_0xffffffff812cf8c0(arg1_00);
            }
            goto code_r0xffffffffc02026f3;
        }
        goto code_r0xffffffffc02027b9;
    }
    pcVar1 = *(code **)pcVar1;
    goto joined_r0xffffffffc0202593;
}
===fmmap_ioctl 0xffffffffc02027d6===

// WARNING: Control flow encountered bad instruction data

undefined8 fcn.ffffffffc02027d6(int64_t arg1, unsigned long arg2, int64_t arg3)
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
    unsigned long var_27h;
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
            uVar5 = fcn.ffffffffc0202510(var_50h);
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
    func_0xffffffff81d0ec10(data.ffffffffc0204280);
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
===fmmap_do_release 0xffffffffc0202906===

// WARNING: Control flow encountered bad instruction data
// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

void sym.fmmap_do_release(int64_t arg1)
{
    int32_t *piVar1;
    int32_t iVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t *piVar5;
    char cVar6;
    
    func_0xffffffff81d0ec10(data.ffffffffc0204280);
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
===fmmap_release 0xffffffffc02029e6===

// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

undefined8 fcn.ffffffffc02029e6(undefined8 placeholder_0, int64_t arg2)
{
    int32_t iVar1;
    int32_t *arg1;
    
    arg1 = *(int32_t **)(arg2 + 200);
    func_0xffffffff81183540(__this_module);
    LOCK();
    iVar1 = *arg1;
    *arg1 = *arg1 + -1;
    UNLOCK();
    if (iVar1 != 1) {
        return 0;
    }
    sym.fmmap_do_release((int64_t)arg1);
    return 0;
}
===fmmap_exit 0xffffffffc0202a20===

// WARNING: Control flow encountered bad instruction data

void sym.fmmap_exit(void)
{
    func_0xffffffff8182cca0(data.ffffffffc0204060);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}
