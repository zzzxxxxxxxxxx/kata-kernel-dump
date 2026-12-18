// ===== fmmap_vq_send_action (0xffffffffc020f170) body=0xffffffffc020f176 =====
// source: virtio_fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

// WARNING: [rz-ghidra] Detected overlap for variable var_a0h
// WARNING: [rz-ghidra] Detected overlap for variable var_79h
// WARNING: [rz-ghidra] Detected overlap for variable var_60h
// WARNING: [rz-ghidra] Detected overlap for variable var_8ch

undefined8 fcn.ffffffffc020f176(int64_t arg1, int64_t arg2)
{
    undefined8 uVar1;
    int32_t iVar2;
    undefined auVar3 [16];
    undefined *puVar4;
    uint32_t uVar5;
    uint32_t uVar6;
    uint32_t uVar7;
    int64_t iVar8;
    undefined8 *puVar9;
    undefined8 uVar10;
    uint64_t uVar11;
    undefined8 extraout_RDX;
    undefined8 extraout_RDX_00;
    undefined8 extraout_RDX_01;
    int64_t iVar12;
    undefined8 *puVar13;
    int32_t iVar14;
    uint32_t uVar15;
    undefined8 *puVar16;
    int32_t iVar17;
    int64_t in_GS_OFFSET;
    undefined auVar18 [16];
    int64_t var_b0h;
    int64_t var_a4h;
    int64_t var_98h;
    int64_t var_90h;
    int64_t var_88h;
    int64_t var_80h;
    int64_t var_78h;
    int64_t var_70h;
    int64_t var_64h;
    int64_t var_38h;
    
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    uVar5 = func_0xffffffff817ca4c0(*(undefined8 *)0xffffffffc0211610);
    iVar17 = (int32_t)(*(int64_t *)(arg1 + 0x12) + 0x1ffU >> 9);
    if (iVar17 == 0) {
        puVar9 = (undefined8 *)0x0;
        var_78h = func_0xffffffff812dc640((uint64_t)uVar5 << 5, 0xcc0);
    } else {
        puVar9 = (undefined8 *)func_0xffffffff8130ebf0((int64_t)iVar17 << 3);
        var_78h = func_0xffffffff812dc640((uint64_t)uVar5 << 5, 0xcc0);
        if (0 < iVar17) {
            puVar13 = puVar9;
            do {
                puVar16 = puVar13 + 1;
                uVar10 = func_0xffffffff8130f770(0xdc0, 0);
                *puVar13 = uVar10;
                puVar13 = puVar16;
            } while (puVar9 + (uint64_t)(iVar17 - 1) + 1 != puVar16);
        }
    }
    uVar11 = 0;
    iVar14 = 0;
    if (*(int64_t *)(arg1 + 0x12) != 0) {
        do {
            iVar2 = iVar14 + 0x1ff;
            if (-1 < iVar14) {
                iVar2 = iVar14;
            }
            *(undefined8 *)(puVar9[iVar2 >> 9] + (int64_t)(iVar14 % 0x200) * 8) = *(undefined8 *)(arg2 + uVar11 * 0x10);
            uVar11 = (uint64_t)(iVar14 + 1);
            iVar14 = iVar14 + 1;
        } while (uVar11 < *(uint64_t *)(arg1 + 0x12));
    }
    uVar6 = (uVar5 - 2) + iVar17;
    uVar7 = uVar6 / (uVar5 - 1);
    if (uVar7 == 0) {
        uVar7 = 1;
    } else {
        auVar3._8_8_ = 0;
        auVar3._0_8_ = (uint64_t)uVar6 % (uint64_t)(uVar5 - 1);
        auVar18 = auVar3 << 0x40;
        if ((int32_t)uVar7 < 1) goto code_r0xffffffffc020f422;
    }
    var_90h._0_4_ = 0;
    iVar14 = 0;
    do {
        *(bool *)(arg1 + 1) = (int32_t)var_90h == 0;
        func_0xffffffff8170b920(var_78h, arg1, 0x1a);
        func_0xffffffff817cd5b0(*(undefined8 *)0xffffffffc0211610, var_78h, 1, arg1, 0xcc0);
        if ((iVar14 < iVar17) && (1 < uVar5)) {
            uVar15 = 1;
            do {
                uVar6 = uVar15;
                iVar8 = (int64_t)iVar14;
                iVar14 = iVar14 + 1;
                iVar12 = (int64_t)(int32_t)uVar6 * 0x20 + var_78h;
                func_0xffffffff8170b920(iVar12, puVar9[iVar8], 0x1000);
                func_0xffffffff817cd5b0(*(undefined8 *)0xffffffffc0211610, iVar12, 1, puVar9[iVar8], 0xcc0);
                if (uVar5 <= uVar6 + 1) break;
                uVar15 = uVar6 + 1;
            } while (iVar14 < iVar17);
            func_0xffffffff817cb970(*(undefined8 *)0xffffffffc0211610);
            if (*(int32_t *)0xffffffffc021160c == 0) {
code_r0xffffffffc020f367:
code_r0xffffffffc020f36c:
                do {
                    func_0xffffffff81137bb0((int64_t)&var_64h + 4, 0);
                    while (iVar8 = func_0xffffffff8113a170(0xffffffffc0211120, (int64_t)&var_64h + 4, 1),
                          *(int32_t *)0xffffffffc021160c == 0) {
                        if (iVar8 != 0) goto code_r0xffffffffc020f36c;
                        func_0xffffffff81d0c1e0();
                    }
                    func_0xffffffff81139850(0xffffffffc0211120);
                } while (*(int32_t *)0xffffffffc021160c == 0);
            }
            *(int32_t *)0xffffffffc021160c = 0;
            auVar18 = func_0xffffffff817cada0(*(undefined8 *)0xffffffffc0211610, &var_64h);
            uVar10 = auVar18._0_8_;
            if (0 < (int32_t)uVar6) {
                uVar15 = 0;
                do {
                    uVar15 = uVar15 + 1;
                    func_0xffffffff817cada0(*(undefined8 *)0xffffffffc0211610, &var_64h);
                    auVar18._8_8_ = extraout_RDX;
                    auVar18._0_8_ = uVar10;
                } while (uVar6 != uVar15);
            }
        } else {
            func_0xffffffff817cb970(*(undefined8 *)0xffffffffc0211610);
            uVar6 = 0;
            if (*(int32_t *)0xffffffffc021160c == 0) goto code_r0xffffffffc020f367;
            *(int32_t *)0xffffffffc021160c = 0;
            auVar18 = func_0xffffffff817cada0(*(undefined8 *)0xffffffffc0211610, &var_64h);
        }
        var_90h._0_4_ = (int32_t)var_90h + 1;
    } while ((int32_t)var_90h < (int32_t)uVar7);
code_r0xffffffffc020f422:
    uVar10 = auVar18._8_8_;
    if (0 < iVar17) {
        puVar13 = puVar9;
        do {
            uVar1 = *puVar13;
            puVar13 = puVar13 + 1;
            func_0xffffffff813132f0(uVar1, 0, uVar10);
            uVar10 = extraout_RDX_00;
        } while (puVar9 + (uint64_t)(iVar17 - 1) + 1 != puVar13);
    }
    if (puVar9 != (undefined8 *)0x0) {
        func_0xffffffff812cf8c0(puVar9);
    }
    func_0xffffffff812dc810();
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return auVar18._0_8_;
    }
    func_0xffffffff81d051b0();
    func_0xffffffff81d12960(0xffffffffc0211608);
    puVar4 = *(undefined **)0xffffffffc0211600;
    *(undefined8 *)(*(undefined **)0xffffffffc0211600 + 0x11) = 0;
    puVar4[0x19] = 0;
    *(undefined8 *)(puVar4 + 1) = 0;
    *(undefined8 *)(puVar4 + 9) = 0;
    *puVar4 = 1;
    *(undefined8 *)(puVar4 + 0x12) = *(undefined8 *)(var_78h + 0x70);
    sym.fmmap_vq_send_action(puVar4, var_78h + 0x88);
    func_0xffffffff81d12a00(0xffffffffc0211608);
    return extraout_RDX_01;
}

