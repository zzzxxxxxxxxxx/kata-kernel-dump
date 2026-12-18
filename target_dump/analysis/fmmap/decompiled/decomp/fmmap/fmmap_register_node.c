// ===== fmmap_register_node (0xffffffffc02014c0) body=0xffffffffc02014c6 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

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

