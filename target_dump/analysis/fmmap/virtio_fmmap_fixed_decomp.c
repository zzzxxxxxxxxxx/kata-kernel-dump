
===== virtio_fmmap_remove (0xffffffffc020f000) body=0xffffffffc020f006 =====

// WARNING: Control flow encountered bad instruction data

void fcn.ffffffffc020f006(int64_t arg1)
{
    (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x28))();
    (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x38))(arg1);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

===== fmmap_notify (0xffffffffc020f040) body=0xffffffffc020f046 =====

// WARNING: Control flow encountered bad instruction data

void fcn.ffffffffc020f046(void)
{
    *(undefined4 *)0xffffffffc021160c = 1;
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

===== virtio_fmmap_probe (0xffffffffc020f070) body=0xffffffffc020f076 =====

// WARNING: Possible PIC construction at 0xffffffffc020f58f: Changing call to branch
// WARNING: Removing unreachable block (ram,0xffffffffc020f594)
// WARNING: Removing unreachable block (ram,0xffffffffc020f59d)
// WARNING: Removing unreachable block (ram,0xffffffffc020f5a1)
// WARNING: [rz-ghidra] Detected overlap for variable var_c8h
// WARNING: [rz-ghidra] Detected overlap for variable var_a1h
// WARNING: [rz-ghidra] Detected overlap for variable var_88h
// WARNING: [rz-ghidra] Detected overlap for variable var_b4h

uint64_t fcn.ffffffffc020f076(int64_t arg1, int64_t arg_8h)
{
    int64_t iVar1;
    undefined8 uVar2;
    code *pcVar3;
    int32_t iVar4;
    undefined auVar5 [16];
    uint32_t uVar6;
    int32_t iVar7;
    uint32_t uVar8;
    undefined8 uVar9;
    int64_t iVar10;
    uint64_t uVar11;
    undefined8 extraout_RDX;
    undefined8 extraout_RDX_00;
    undefined8 *puVar12;
    undefined8 *puVar13;
    undefined8 *puVar14;
    uint32_t uVar15;
    undefined8 *puVar16;
    undefined *puVar17;
    int32_t iVar18;
    undefined8 *unaff_R12;
    undefined8 *puVar19;
    uint64_t unaff_R13;
    uint64_t unaff_R14;
    undefined8 *unaff_R15;
    int64_t in_GS_OFFSET;
    undefined auVar20 [16];
    int64_t var_d8h;
    int64_t var_cch;
    int64_t var_c0h;
    int64_t var_b8h;
    int64_t var_b0h;
    int64_t var_a8h;
    int64_t var_a0h;
    int64_t var_98h;
    int64_t var_8ch;
    int64_t var_60h;
    undefined8 uStack_28;
    int64_t var_20h;
    int64_t var_18h;
    
    puVar13 = &uStack_28;
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_20h = (int64_t)sym.fmmap_notify;
    *(undefined **)0xffffffffc0211600 =
         (undefined *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc8, 0xdc0, 0x1a);
    puVar16 = (undefined8 *)0x1;
    uVar6 = (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x30))(arg1, 1, &uStack_28, &var_20h, 0xffffffffc0211010, 0);
    uVar11 = (uint64_t)uVar6;
    if (uVar6 == 0) {
        *(undefined8 *)0xffffffffc0211610 = uStack_28;
        func_0xffffffffc0201000(0xffffffffc0211110);
        func_0xffffffff811545a0(0xffffffffc02130f4);
        uVar6 = (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x18))(arg1);
        if ((uVar6 & 4) != 0) {
    // WARNING: Does not return
            pcVar3 = (code *)invalidInstructionException();
            (*pcVar3)();
        }
        puVar16 = (undefined8 *)(uint64_t)(uVar6 & 0xff | 4);
        puVar17 = (undefined *)arg1;
        (**(code **)(*(int64_t *)(arg1 + 0x2f0) + 0x20))();
    } else {
        puVar17 = (undefined *)0xffffffffc02130d0;
        func_0xffffffff811545a0();
    }
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar11;
    }
    func_0xffffffff81d051b0();
    do {
        *(undefined8 **)((int64_t)puVar13 + -8) = unaff_R15;
        *(uint64_t *)((int64_t)puVar13 + -0x10) = unaff_R14;
        *(uint64_t *)((int64_t)puVar13 + -0x18) = unaff_R13;
        *(undefined8 **)((int64_t)puVar13 + -0x20) = unaff_R12;
        *(uint64_t *)((int64_t)puVar13 + -0x28) = uVar11;
        *(int64_t *)((int64_t)puVar13 + -0x30) = arg1;
        *(undefined **)((int64_t)puVar13 + -0xb0) = puVar17;
        *(undefined8 *)((int64_t)puVar13 + -0x38) = *(undefined8 *)(in_GS_OFFSET + 0x20b70);
        *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f1a6;
        uVar6 = func_0xffffffff817ca4c0(*(undefined8 *)0xffffffffc0211610);
        *(uint32_t *)((int64_t)puVar13 + -0xa4) = uVar6;
        iVar10 = *(int64_t *)(*(int64_t *)((int64_t)puVar13 + -0xb0) + 0x12);
        *(int64_t *)((int64_t)puVar13 + -0xa0) = *(int64_t *)((int64_t)puVar13 + -0xb0);
        unaff_R13 = iVar10 + 0x1ffU >> 9;
        iVar18 = (int32_t)unaff_R13;
        *(int32_t *)((int64_t)puVar13 + -0xb0) = iVar18;
        puVar12 = (undefined8 *)arg1;
        if (iVar18 == 0) {
            unaff_R15 = (undefined8 *)0x0;
            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f1e2;
            uVar9 = func_0xffffffff812dc640((uint64_t)uVar6 << 5, 0xcc0);
            iVar10 = *(int64_t *)((int64_t)puVar13 + -0xa0);
            *(undefined8 *)((int64_t)puVar13 + -0x78) = uVar9;
        } else {
            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f4df;
            unaff_R15 = (undefined8 *)func_0xffffffff8130ebf0((int64_t)iVar18 << 3);
            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f4f4;
            uVar9 = func_0xffffffff812dc640((uint64_t)*(uint32_t *)((int64_t)puVar13 + -0xa4) << 5, 0xcc0);
            iVar10 = *(int64_t *)((int64_t)puVar13 + -0xa0);
            *(undefined8 *)((int64_t)puVar13 + -0x78) = uVar9;
            if (0 < iVar18) {
                puVar12 = unaff_R15 + (uint64_t)(iVar18 - 1) + 1;
                puVar19 = unaff_R15;
                do {
                    unaff_R12 = puVar19 + 1;
                    *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f526;
                    uVar9 = func_0xffffffff8130f770(0xdc0, 0);
                    *puVar19 = uVar9;
                    puVar19 = unaff_R12;
                } while (puVar12 != unaff_R12);
            }
        }
        uVar11 = 0;
        iVar7 = 0;
        if (*(int64_t *)(iVar10 + 0x12) != 0) {
            do {
                iVar4 = iVar7 + 0x1ff;
                if (-1 < iVar7) {
                    iVar4 = iVar7;
                }
                *(undefined8 *)(unaff_R15[iVar4 >> 9] + (int64_t)(iVar7 % 0x200) * 8) = puVar16[uVar11 * 2];
                uVar11 = (uint64_t)(iVar7 + 1);
                iVar7 = iVar7 + 1;
            } while (uVar11 < *(uint64_t *)(iVar10 + 0x12));
        }
        uVar15 = *(int32_t *)((int64_t)puVar13 + -0xa4) - 1;
        uVar6 = *(int32_t *)((int64_t)puVar13 + -0xa4) + -2 + iVar18;
        uVar8 = uVar6 / uVar15;
        if (uVar8 == 0) {
            uVar8 = 1;
code_r0xffffffffc020f25a:
            *(uint64_t *)((int64_t)puVar13 + -0x70) = unaff_R13;
            puVar16 = (undefined8 *)0xffffffffc0211120;
            *(undefined4 *)((int64_t)puVar13 + -0x90) = 0;
            iVar1 = *(int64_t *)((int64_t)puVar13 + -0x78);
            *(undefined **)((int64_t)puVar13 + -0x98) = (undefined *)((int64_t)puVar13 + -100);
            *(undefined8 **)((int64_t)puVar13 + -0xa0) = unaff_R15;
            *(uint32_t *)((int64_t)puVar13 + -0x80) = uVar8;
            *(int64_t *)((int64_t)puVar13 + -0x88) = iVar10;
            *(bool *)((int64_t)puVar13 + -0x79) = 1 < *(uint32_t *)((int64_t)puVar13 + -0xa4);
            unaff_R12 = (undefined8 *)0x0;
            do {
                puVar12 = *(undefined8 **)((int64_t)puVar13 + -0x88);
                *(bool *)((int64_t)puVar12 + 1) = *(int32_t *)((int64_t)puVar13 + -0x90) == 0;
                *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f2b7;
                func_0xffffffff8170b920(iVar1, puVar12, 0x1a);
                *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f2d4;
                func_0xffffffff817cd5b0(*(undefined8 *)0xffffffffc0211610, iVar1, 1, puVar12, 0xcc0);
                if (((int32_t)unaff_R12 < *(int32_t *)((int64_t)puVar13 + -0xb0)) &&
                   (*(char *)((int64_t)puVar13 + -0x79) != '\0')) {
                    uVar8 = 1;
                    do {
                        uVar6 = uVar8;
                        iVar18 = (int32_t)unaff_R12;
                        uVar15 = iVar18 + 1;
                        unaff_R12 = (undefined8 *)(uint64_t)uVar15;
                        puVar19 = (undefined8 *)(*(int64_t *)((int64_t)puVar13 + -0xa0) + (int64_t)iVar18 * 8);
                        puVar12 = (undefined8 *)((int64_t)(int32_t)uVar6 * 0x20 + iVar1);
                        uVar9 = *puVar19;
                        *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f321;
                        func_0xffffffff8170b920(puVar12, uVar9, 0x1000);
                        uVar9 = *puVar19;
                        *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f33e;
                        func_0xffffffff817cd5b0(*(undefined8 *)0xffffffffc0211610, puVar12, 1, uVar9, 0xcc0);
                        if (*(uint32_t *)((int64_t)puVar13 + -0xa4) <= uVar6 + 1) break;
                        uVar8 = uVar6 + 1;
                    } while ((int32_t)uVar15 < *(int32_t *)((int64_t)puVar13 + -0xb0));
                    *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f35d;
                    func_0xffffffff817cb970(*(undefined8 *)0xffffffffc0211610);
                    if (*(int32_t *)0xffffffffc021160c == 0) {
code_r0xffffffffc020f367:
                        puVar12 = (undefined8 *)((int64_t)puVar13 + -0x60);
code_r0xffffffffc020f36c:
                        do {
                            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f376;
                            func_0xffffffff81137bb0(puVar12, 0);
                            while( true ) {
                                *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f392;
                                iVar10 = func_0xffffffff8113a170(0xffffffffc0211120, puVar12, 1);
                                if (*(int32_t *)0xffffffffc021160c != 0) break;
                                if (iVar10 != 0) goto code_r0xffffffffc020f36c;
                                *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f382;
                                func_0xffffffff81d0c1e0();
                            }
                            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f3a7;
                            func_0xffffffff81139850(0xffffffffc0211120);
                        } while (*(int32_t *)0xffffffffc021160c == 0);
                    }
                    *(int32_t *)0xffffffffc021160c = 0;
                    *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f3cc;
                    auVar20 = func_0xffffffff817cada0
                                        (*(undefined8 *)0xffffffffc0211610, *(undefined8 *)((int64_t)puVar13 + -0x98));
                    uVar9 = auVar20._0_8_;
                    if (0 < (int32_t)uVar6) {
                        *(int32_t *)((int64_t)puVar13 + -0x8c) = (int32_t)unaff_R12;
                        uVar8 = 0;
                        puVar12 = *(undefined8 **)((int64_t)puVar13 + -0x98);
                        do {
                            uVar8 = uVar8 + 1;
                            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f3f6;
                            func_0xffffffff817cada0(*(undefined8 *)0xffffffffc0211610, puVar12);
                            auVar20._8_8_ = extraout_RDX;
                            auVar20._0_8_ = uVar9;
                        } while (uVar6 != uVar8);
                        unaff_R12 = (undefined8 *)(uint64_t)*(uint32_t *)((int64_t)puVar13 + -0x8c);
                    }
                } else {
                    *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f48f;
                    func_0xffffffff817cb970(*(undefined8 *)0xffffffffc0211610);
                    uVar6 = 0;
                    if (*(int32_t *)0xffffffffc021160c == 0) goto code_r0xffffffffc020f367;
                    *(int32_t *)0xffffffffc021160c = 0;
                    *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f4ba;
                    auVar20 = func_0xffffffff817cada0
                                        (*(undefined8 *)0xffffffffc0211610, *(undefined8 *)((int64_t)puVar13 + -0x98));
                }
                *(int32_t *)((int64_t)puVar13 + -0x90) = *(int32_t *)((int64_t)puVar13 + -0x90) + 1;
            } while (*(int32_t *)((int64_t)puVar13 + -0x90) < *(int32_t *)((int64_t)puVar13 + -0x80));
            unaff_R13 = *(uint64_t *)((int64_t)puVar13 + -0x70);
            unaff_R15 = *(undefined8 **)((int64_t)puVar13 + -0xa0);
        } else {
            auVar5._8_8_ = 0;
            auVar5._0_8_ = (uint64_t)uVar6 % (uint64_t)uVar15;
            auVar20 = auVar5 << 0x40;
            if (0 < (int32_t)uVar8) goto code_r0xffffffffc020f25a;
        }
        uVar9 = auVar20._8_8_;
        unaff_R14 = auVar20._0_8_;
        if (0 < (int32_t)unaff_R13) {
            unaff_R12 = unaff_R15 + (uint64_t)((int32_t)unaff_R13 - 1) + 1;
            puVar16 = unaff_R15;
            do {
                uVar2 = *puVar16;
                puVar16 = puVar16 + 1;
                *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f442;
                func_0xffffffff813132f0(uVar2, 0, uVar9);
                uVar9 = extraout_RDX_00;
            } while (unaff_R12 != puVar16);
        }
        if (unaff_R15 != (undefined8 *)0x0) {
            *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f454;
            func_0xffffffff812cf8c0(unaff_R15);
        }
        arg1 = *(undefined8 *)((int64_t)puVar13 + -0x78);
        *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f45e;
        func_0xffffffff812dc810();
        if (*(int64_t *)((int64_t)puVar13 + -0x38) == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
            return unaff_R14;
        }
        *(undefined8 *)((int64_t)puVar13 + -0xb8) = 0xffffffffc020f53d;
        func_0xffffffff81d051b0();
        *(undefined8 **)((int64_t)puVar13 + -0xb8) = puVar16;
        uVar11 = 0xffffffffc0211608;
        *(undefined8 **)((int64_t)puVar13 + -0xc0) = puVar12;
        *(undefined8 *)((int64_t)puVar13 + -200) = 0xffffffffc020f55a;
        func_0xffffffff81d12960(0xffffffffc0211608);
        puVar17 = *(undefined **)0xffffffffc0211600;
        puVar16 = (undefined8 *)(arg1 + 0x88);
        *(undefined8 *)(*(undefined **)0xffffffffc0211600 + 0x11) = 0;
        puVar17[0x19] = 0;
        *(undefined8 *)(puVar17 + 1) = 0;
        *(undefined8 *)(puVar17 + 9) = 0;
        *puVar17 = 1;
        *(undefined8 *)(puVar17 + 0x12) = *(undefined8 *)(arg1 + 0x70);
        puVar14 = (undefined8 *)((int64_t)puVar13 + -200);
        puVar13 = (undefined8 *)((int64_t)puVar13 + -200);
        *puVar14 = 0xffffffffc020f594;
    } while( true );
}

===== fmmap_vq_send_action (0xffffffffc020f170) body=0xffffffffc020f176 =====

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

===== virtio_fmmap_reg (0xffffffffc020f540) body=0xffffffffc020f546 =====

undefined8 fcn.ffffffffc020f546(int64_t arg1)
{
    undefined *puVar1;
    undefined8 extraout_RDX;
    
    func_0xffffffff81d12960(0xffffffffc0211608);
    puVar1 = *(undefined **)0xffffffffc0211600;
    *(undefined8 *)(*(undefined **)0xffffffffc0211600 + 0x11) = 0;
    puVar1[0x19] = 0;
    *(undefined8 *)(puVar1 + 1) = 0;
    *(undefined8 *)(puVar1 + 9) = 0;
    *puVar1 = 1;
    *(undefined8 *)(puVar1 + 0x12) = *(undefined8 *)(arg1 + 0x70);
    sym.fmmap_vq_send_action(puVar1, arg1 + 0x88);
    func_0xffffffff81d12a00(0xffffffffc0211608);
    return extraout_RDX;
}

===== virtio_fmmap_unreg (0xffffffffc020f5b0) body=0xffffffffc020f5b6 =====

uint64_t fcn.ffffffffc020f5b6(int64_t arg1, int64_t arg_8h)
{
    undefined *puVar1;
    uint64_t extraout_RDX;
    
    func_0xffffffff81d12960(0xffffffffc0211608);
    puVar1 = *(undefined **)0xffffffffc0211600;
    *(undefined8 *)(*(undefined **)0xffffffffc0211600 + 1) = 0;
    *(undefined8 *)(puVar1 + 9) = 0;
    *(undefined8 *)(puVar1 + 0x11) = 0;
    puVar1[0x19] = 0;
    *puVar1 = 2;
    *(undefined8 *)(puVar1 + 2) = *(undefined8 *)(arg1 + 8);
    sym.fmmap_vq_send_action(puVar1, 0);
    func_0xffffffff81d12a00(0xffffffffc0211608);
    return extraout_RDX & 0xffffffff;
}

===== virtio_fmmap_driver_exit (0xffffffffc020f610) body=0xffffffffc020f610 =====

// WARNING: Control flow encountered bad instruction data

void sym.virtio_fmmap_driver_exit(void)
{
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}
