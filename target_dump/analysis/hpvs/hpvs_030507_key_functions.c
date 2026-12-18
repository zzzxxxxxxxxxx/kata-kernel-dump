/* hpvs_030507 3.5.7 key function decompilations (rz-ghidra, analysis ELF: stack_chk_fail call replaced by ud2).
 * Module text VA 0xffffffffc023e000. No code-byte repairs were required in hpvs_030507.text.
 * Symbols were reconstructed from core_kallsyms with damaged st_value low bytes fixed; see REPORT.md. */

/* === pfs_init @ entry 0xffffffffc0263740 body 0xffffffffc0263746 size 0x10e (source key1.txt) === */
int32_t fcn.ffffffffc0263746(void)
{
    int64_t *piVar1;
    int32_t iVar2;
    int32_t iVar3;
    
    iVar2 = func_0xffffffff817c9a30(*(undefined8 *)0xffffffffc028a6a8);
    if (iVar2 < 0) {
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027ad80, 0xffffffffc0295868);
            if (iVar3 != 0) {
                func_0xffffffff811545a0(0xffffffffc029ad80, 0xffffffffc0295868);
            }
            LOCK();
            piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar1 = *piVar1 + 1;
            UNLOCK();
        }
    } else {
        iVar2 = func_0xffffffff8138ff70(*(undefined8 *)0xffffffffc028a6c0);
        if (iVar2 < 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027ad40, 0xffffffffc0295868);
                if (iVar3 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029adc0, 0xffffffffc0295868);
                }
                LOCK();
                piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar1 = *piVar1 + 1;
                UNLOCK();
            }
            func_0xffffffff817c9bc0(*(undefined8 *)0xffffffffc028a6a8);
            return iVar2;
        }
    }
    return iVar2;
}

/* === pfs_init_module @ entry 0xffffffffc02401a0 body 0xffffffffc02401a6 size 0x15b (source key1.txt) === */
int32_t fcn.ffffffffc02401a6(int64_t arg_8h, int64_t arg_40h)
{
    uint32_t uVar1;
    int64_t *piVar2;
    undefined8 uVar3;
    int32_t iVar4;
    int32_t iVar5;
    undefined8 *puVar6;
    int32_t iVar7;
    undefined8 *puVar8;
    
    puVar8 = (undefined8 *)0xffffffffc027eba0;
    iVar7 = 0;
    puVar6 = (undefined8 *)0xffffffffc027eba0;
    while( true ) {
        uVar3 = *puVar6;
        func_0xffffffff811545a0(0xffffffffc02ada76, uVar3);
        iVar4 = (*(code *)puVar6[1])(0xffffffffc0281180);
        if (iVar4 != 0) break;
        iVar7 = iVar7 + 1;
        puVar6 = puVar6 + 6;
        if (iVar7 == 7) {
            do {
                puVar6 = puVar8 + 6;
                func_0xffffffff811545a0(0xffffffffc02ada8d, *puVar8);
                (*(code *)puVar8[5])(0, 0xffffffffc0281180);
                puVar8 = puVar6;
            } while (puVar6 != (undefined8 *)0xffffffffc027ecf0);
            return 0;
        }
    }
    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
        iVar5 = func_0xffffffff81cf0ab0(0xffffffffc02776a0, 0xffffffffc0294be0);
        if (iVar5 != 0) {
            func_0xffffffff811545a0(0xffffffffc0297998, uVar3, iVar4);
        }
        LOCK();
        piVar2 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
        *piVar2 = *piVar2 + 1;
        UNLOCK();
    }
    uVar1 = iVar7 - 1;
    if (iVar7 == 0) {
        return iVar4;
    }
    puVar8 = (undefined8 *)((int64_t)(int32_t)uVar1 * 0x30 + -0x3fd81460);
    do {
        puVar6 = puVar8 + -6;
        func_0xffffffff811545a0(0xffffffffc02ada5c, *puVar8);
        (*(code *)puVar8[2])(0xffffffffc0281180);
        puVar8 = puVar6;
    } while (puVar6 != (undefined8 *)(((int64_t)(int32_t)uVar1 - (uint64_t)uVar1) * 0x30 + -0x3fd81490));
    return iVar4;
}

// WARNING: Variable defined which should be unmapped: var_18h
// WARNING: [rz-ghidra] Removing arg arg_36h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_34h because it doesn't fit into ProtoModel

/* === pfs_upgrade_stage @ entry 0xffffffffc0240300 body 0xffffffffc0240306 size 0x299 (source key1.txt) === */
undefined8 fcn.ffffffffc0240306(int64_t arg1, int64_t arg2, int64_t arg_8h, int64_t arg_20h)
{
    int64_t *piVar1;
    uint16_t uVar2;
    uint16_t uVar3;
    int64_t iVar4;
    code *pcVar5;
    int64_t iVar6;
    char cVar7;
    uint32_t uVar8;
    int32_t iVar9;
    undefined8 uVar10;
    int64_t *piVar11;
    int64_t *piVar12;
    int64_t iVar13;
    int64_t var_38h;
    int64_t var_18h;
    
    *(int32_t *)0xffffffffc0282580 = (int32_t)arg2;
    if (*(int32_t *)0xffffffffc0282580 < 5) {
        if (*(int32_t *)0xffffffffc0282580 < 3) {
            if (*(int32_t *)0xffffffffc0282580 == 1) {
                piVar12 = *(int64_t **)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
                if ((int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28) == piVar12) {
                    return 0;
                }
                *(undefined4 *)0xffffffffc0282580 = 1;
                while( true ) {
                    uVar2 = *(uint16_t *)((int64_t)piVar12 + 0x2e);
                    uVar3 = *(uint16_t *)((int64_t)piVar12 + 0x2c);
                    if (uVar3 < uVar2) {
                        iVar13 = (uint64_t)uVar3 * 0x140;
                        do {
                            uVar10 = sym.fsvq_flush_done_work(piVar12[3] + iVar13, 0);
                            if ((int32_t)uVar10 != 0) {
                                return uVar10;
                            }
                            iVar13 = iVar13 + 0x140;
                        } while (((uint64_t)uVar3 + 1 + (uint64_t)((uVar2 - 1) - (uint32_t)uVar3 & 0xffff)) * 0x140 !=
                                 iVar13);
                    }
                    uVar10 = func_0xffffffffc02190e0();
                    if ((int32_t)uVar10 != 0) break;
                    piVar12 = (int64_t *)*piVar12;
                    if (piVar12 == (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28)) {
                        return 0;
                    }
                }
                return uVar10;
            }
            if (*(int32_t *)0xffffffffc0282580 == 2) {
                sym.flush_pgvs_wqs();
                piVar12 = *(int64_t **)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
                if (piVar12 != (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28)) {
                    do {
                        uVar10 = sym.virtio_fs_drain_vqs_upgrade(piVar12 + -1);
                        if ((int32_t)uVar10 != 0) {
                            return uVar10;
                        }
                        piVar12 = (int64_t *)*piVar12;
                    } while (piVar12 != (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28));
                }
                sym.flush_pgvs_wqs();
                return 0;
            }
            if (*(int32_t *)0xffffffffc0282580 == 0) {
                uVar8 = *(uint32_t *)(arg1 + 0x10);
                if (0x75ab < uVar8) {
                    if (uVar8 < 0x75b1) {
                        cVar7 = sym.hpvs_fs_degrade_check_030128();
                        if (cVar7 == '\0') {
                            return 0xffffffa1;
                        }
                        uVar8 = *(uint32_t *)(arg1 + 0x10);
                    }
                    if (uVar8 < 0x75b5) {
                        cVar7 = sym.vduse_degrade_check_030132();
                        if (cVar7 == '\0') {
                            return 0xffffffa1;
                        }
                        uVar8 = *(uint32_t *)(arg1 + 0x10);
                    }
                    if (uVar8 < 0x75c8) {
                        cVar7 = sym.hpfs_degrade_check_030151();
                        if (cVar7 == '\0') {
                            return 0xffffffa1;
                        }
                        uVar8 = *(uint32_t *)(arg1 + 0x10);
                    }
                    if (uVar8 < 0x75c9) {
                        func_0xffffffff811545a0(0xffffffffc02979d0);
                    } else if (uVar8 == 0x75d0) {
                        func_0xffffffff811545a0(0xffffffffc0297a38);
                    } else if (uVar8 < 0x75d5) {
                        func_0xffffffff811545a0(0xffffffffc0297a88);
                    } else if (uVar8 == 0x75d5) {
                        func_0xffffffff811545a0(0xffffffffc0297ae0);
                    } else if (uVar8 < 0x7725) {
                        func_0xffffffff811545a0(0xffffffffc0297b38);
                    } else {
                        if ((uVar8 < *(uint32_t *)0xffffffffc0281190) && (uVar8 < 0x7727)) {
                            cVar7 = sym.hpvs_fs_degrade_check_readdir_path();
                            if (cVar7 == '\0') {
                                func_0xffffffff811545a0(0xffffffffc0297b90);
                                return 0xffffffa1;
                            }
                            uVar8 = *(uint32_t *)(arg1 + 0x10);
                        }
                        if (0x7728 < uVar8) {
                            return 0;
                        }
                        func_0xffffffff811545a0(0xffffffffc0297be8);
                    }
                }
                return 0xffffffa1;
            }
code_r0xffffffffc0240408:
            if ((*(int64_t *)0xffffffffc028a670 != 0) && (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                LOCK();
                piVar12 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 0x10);
                *piVar12 = *piVar12 + 1;
                UNLOCK();
            }
            iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0277760, 0xffffffffc0294c10);
            if (iVar9 != 0) {
    // WARNING: Does not return
                pcVar5 = (code *)invalidInstructionException();
                (*pcVar5)();
            }
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0277720, 0xffffffffc0294c10);
                if (iVar9 != 0) {
                    func_0xffffffff811545a0(0xffffffffc0297c88, 0xffffffffc0294c10, arg2 & 0xffffffff);
                }
                LOCK();
                piVar12 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar12 = *piVar12 + 1;
                UNLOCK();
            }
            return 0xffffffea;
        }
    } else if (*(int32_t *)0xffffffffc0282580 < 8) {
        if (*(int32_t *)0xffffffffc0282580 == 5) {
            uVar8 = *(uint32_t *)(arg1 + 0x10);
            func_0xffffffff810fed20(*(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0x60));
            func_0xffffffff810fed20(*(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0x68));
            piVar12 = *(int64_t **)(*(int64_t *)0xffffffffc028a748 + 0x30);
            if (piVar12 != (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30)) {
                do {
                    cVar7 = func_0xffffffff81102a60(piVar12 + 0x11);
                    if ((0x75a6 < uVar8) && (cVar7 != '\0')) {
                        piVar11 = (int64_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0xdc0, 0x28);
                        if (piVar11 == (int64_t *)0x0) {
                            return 0xfffffff4;
                        }
                        *piVar11 = (int64_t)(piVar12 + 0x11);
                        iVar6 = *(int64_t *)0xffffffffc028a748;
                        piVar1 = piVar11 + 1;
                        iVar4 = *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xe8);
                        iVar13 = *(int64_t *)0xffffffffc028a748 + 0xe8;
                        cVar7 = func_0xffffffff81729e20(piVar1, iVar13, iVar4);
                        if (cVar7 != '\0') {
                            *(int64_t **)(iVar4 + 8) = piVar1;
                            piVar11[1] = iVar4;
                            piVar11[2] = iVar13;
                            *(int64_t **)(iVar6 + 0xe8) = piVar1;
                        }
                    }
                    piVar12 = (int64_t *)*piVar12;
                } while (piVar12 != (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30));
            }
            return 0;
        }
    } else {
        if (*(int32_t *)0xffffffffc0282580 != 8) goto code_r0xffffffffc0240408;
        sym.virtio_fs_upgrade_end();
        sym.vduse_upgrade_end();
    }
    return 0;
}

/* === pfs_upgrade_module @ entry 0xffffffffc02405a0 body 0xffffffffc02405a6 size 0x1b2 (source key1.txt) === */
int32_t fcn.ffffffffc02405a6(int64_t arg1)
{
    uint32_t uVar1;
    int64_t *piVar2;
    undefined8 uVar3;
    int32_t iVar4;
    int32_t iVar5;
    undefined8 *puVar6;
    int32_t iVar7;
    undefined8 *puVar8;
    
    puVar8 = (undefined8 *)0xffffffffc027eba0;
    puVar6 = (undefined8 *)0xffffffffc027eba0;
    uVar1 = *(uint32_t *)(arg1 + 0x28);
    if (*(uint32_t *)0xffffffffc02811a8 < *(uint32_t *)(arg1 + 0x28)) {
        uVar1 = *(uint32_t *)0xffffffffc02811a8;
    }
    iVar7 = 0;
    func_0xffffffff81d05fe0(*(undefined8 *)0xffffffffc02811a0, *(undefined8 *)(arg1 + 0x20), (uint64_t)uVar1 * 0x18);
    do {
        uVar3 = *puVar6;
        func_0xffffffff811545a0(0xffffffffc02adaa6, uVar3);
        iVar4 = (*(code *)puVar6[3])(arg1, 0xffffffffc0281180);
        if (iVar4 != 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar5 = func_0xffffffff81cf0ab0(0xffffffffc02776e0, 0xffffffffc0294bf0);
                if (iVar5 != 0) {
                    func_0xffffffff811545a0(0xffffffffc0297998, uVar3, iVar4);
                }
                LOCK();
                piVar2 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar2 = *piVar2 + 1;
                UNLOCK();
            }
            uVar1 = iVar7 - 1;
            if (iVar7 != 0) {
                puVar8 = (undefined8 *)((int64_t)(int32_t)uVar1 * 0x30 + -0x3fd81460);
                do {
                    puVar6 = puVar8 + -6;
                    func_0xffffffff811545a0(0xffffffffc02ada42, *puVar8);
                    (*(code *)puVar8[4])(0xffffffffc0281180, arg1);
                    puVar8 = puVar6;
                } while (puVar6 != (undefined8 *)(((int64_t)(int32_t)uVar1 - (uint64_t)uVar1) * 0x30 + -0x3fd81490));
            }
            func_0xffffffff81d062a0
                      (*(undefined8 *)0xffffffffc02811a0, 0, (uint64_t)*(uint32_t *)0xffffffffc02811a8 * 0x18);
            return iVar4;
        }
        iVar7 = iVar7 + 1;
        puVar6 = puVar6 + 6;
    } while (iVar7 != 7);
    do {
        puVar6 = puVar8 + 6;
        func_0xffffffff811545a0(0xffffffffc02ada8d, *puVar8);
        (*(code *)puVar8[5])(arg1, 0xffffffffc0281180);
        puVar8 = puVar6;
    } while (puVar6 != (undefined8 *)0xffffffffc027ecf0);
    return 0;
}

/* === pfs_degrade @ entry 0xffffffffc0263900 body 0xffffffffc0263906 size 0x6f (source key1.txt) === */
void fcn.ffffffffc0263906(undefined8 placeholder_0, int64_t arg2)
{
    uint8_t *puVar1;
    int64_t *piVar2;
    int64_t iVar3;
    uint32_t uVar4;
    int64_t *piVar5;
    
    piVar2 = *(int64_t **)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
    piVar5 = (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
    do {
        if (piVar5 == piVar2) {
            return;
        }
        while ((0x75ac < *(uint32_t *)(arg2 + 0x10) ||
               (*(uint8_t *)(piVar2 + 5) = *(uint8_t *)(piVar2 + 5) & 0xf9, (int32_t)piVar2[4] == 0))) {
            piVar2 = (int64_t *)*piVar2;
            if (piVar5 == piVar2) {
                return;
            }
        }
        uVar4 = 0;
        do {
            iVar3 = (int64_t)(int32_t)uVar4;
            uVar4 = uVar4 + 1;
            puVar1 = (uint8_t *)(iVar3 * 0x140 + piVar2[3] + 0xe8);
            *puVar1 = *puVar1 & 0xcf;
        } while (uVar4 < *(uint32_t *)(piVar2 + 4));
        piVar2 = (int64_t *)*piVar2;
    } while( true );
}

/* === pfs_upgrade @ entry 0xffffffffc02638f0 body 0xffffffffc02638f6 size 0x9 (source key1.txt) === */
undefined8 fcn.ffffffffc02638f6(void)
{
    return 0;
}

/* === pfs_gvs_upgrade @ entry 0xffffffffc02634d0 body 0xffffffffc02634d6 size 0x20c (source key2.txt) === */
undefined8 fcn.ffffffffc02634d6(int64_t arg1, int64_t arg_60h, int64_t arg_68h)
{
    int64_t *piVar1;
    uint32_t uVar2;
    int32_t iVar3;
    int64_t iVar4;
    undefined8 uVar5;
    uint64_t uVar6;
    int64_t iVar7;
    
    iVar4 = sym.plit_0xffffffffc0240800(2);
    uVar2 = *(uint32_t *)0xffffffff82b73fc8;
    if (0x75b0 < *(uint32_t *)(arg1 + 0x10)) {
        *(int64_t *)0xffffffffc028a6b0 = iVar4;
        return 0;
    }
    *(int64_t *)0xffffffffc028a6b0 = iVar4;
    *(int16_t *)(iVar4 + 0x5c) = (int16_t)*(uint32_t *)0xffffffff82b73fc8;
    uVar5 = func_0xffffffff812dc640((uint64_t)(uVar2 & 0xffff) << 3, 0xdc0);
    iVar7 = *(int64_t *)0xffffffffc028a6b0;
    *(undefined8 *)(iVar4 + 0x60) = uVar5;
    iVar4 = *(int64_t *)(iVar7 + 0x60);
    if (iVar4 == 0) {
        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc0263596;
        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027ae40, 0xffffffffc0295880);
        if (iVar3 != 0) {
            func_0xffffffff811545a0(0xffffffffc029acd0, 0xffffffffc0295880);
        }
    } else {
        uVar6 = 0;
        if (*(int16_t *)(iVar7 + 0x5c) != 0) {
            do {
                uVar5 = func_0xffffffff81104170
                                  (0xffffffffc02aeb14, 0x52, *(int32_t *)0xffffffff82b73430 * 2, uVar6 & 0xffffffff);
                *(undefined8 *)(iVar4 + uVar6 * 8) = uVar5;
                iVar4 = *(int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x60);
                if (*(int64_t *)(iVar4 + uVar6 * 8) == 0) {
                    if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc0263596;
                    iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027ae00, 0xffffffffc0295880);
                    if (iVar3 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029ac98, 0xffffffffc0295880);
                    }
                    goto code_r0xffffffffc026365c;
                }
                uVar6 = uVar6 + 1;
                iVar7 = *(int64_t *)0xffffffffc028a6b0;
            } while ((int32_t)uVar6 < (int32_t)(uint32_t)*(uint16_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x5c));
        }
        uVar5 = func_0xffffffff81104170(0xffffffffc02aeb22, 0x10, 0);
        *(undefined8 *)(iVar7 + 0x68) = uVar5;
        if (*(int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x68) != 0) {
            return 0;
        }
        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc0263596;
        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027adc0, 0xffffffffc0295880);
        if (iVar3 != 0) {
            func_0xffffffff811545a0(0xffffffffc029ad40, 0xffffffffc0295880);
        }
    }
code_r0xffffffffc026365c:
    LOCK();
    piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
code_r0xffffffffc0263596:
    if (*(uint32_t *)(arg1 + 0x10) < 0x75b1) {
        func_0xffffffffc02629e0();
    }
    return 0xfffffff4;
}

/* === pfs_gvs_cleanup @ entry 0xffffffffc0263400 body 0xffffffffc0263406 size 0xcc (source key2.txt) === */
void fcn.ffffffffc0263406(void)
{
    undefined8 *puVar1;
    int64_t iVar2;
    int64_t iVar3;
    
    sym.vs_clean_gv(2);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a6b0)[8]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a6b0)[10]);
    if ((*(undefined8 **)0xffffffffc028a6b0)[0xd] != 0) {
        func_0xffffffff81103160();
    }
    iVar3 = (*(undefined8 **)0xffffffffc028a6b0)[0xc];
    if (iVar3 != 0) {
        if (*(int16_t *)((int64_t)*(undefined8 **)0xffffffffc028a6b0 + 0x5c) != 0) {
            iVar2 = 0;
            puVar1 = *(undefined8 **)0xffffffffc028a6b0;
            do {
                if (*(int64_t *)(iVar3 + iVar2 * 8) != 0) {
                    func_0xffffffff81103160();
                    puVar1 = *(undefined8 **)0xffffffffc028a6b0;
                }
                iVar2 = iVar2 + 1;
                iVar3 = puVar1[0xc];
            } while ((int32_t)iVar2 < (int32_t)(uint32_t)*(uint16_t *)((int64_t)puVar1 + 0x5c));
        }
        func_0xffffffff812dc810();
    }
    if ((*(undefined8 **)0xffffffffc028a6b0)[7] != 0) {
        func_0xffffffff81103160();
    }
    func_0xffffffff812dc810(**(undefined8 **)0xffffffffc028a6b0);
    func_0xffffffff812dc810(*(undefined8 **)0xffffffffc028a6b0);
    *(undefined8 *)0xffffffffc028a6b0 = (undefined8 *)0x0;
    return;
}

/* === pfs_gvs_stage2 @ entry 0xffffffffc0263700 body 0xffffffffc0263706 size 0x34 (source key1.txt) === */
void fcn.ffffffffc0263706(void)
{
    int64_t iVar1;
    
    iVar1 = *(int64_t *)0xffffffffc028a6a8;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6a8 + 0x90) = 0xffffffffc02958b0;
    *(undefined8 *)(iVar1 + 0x98) = 0xffffffffc02958c8;
    *(undefined4 *)(iVar1 + 0xa0) = 3;
    return;
}

// WARNING: [rz-ghidra] Detected overlap for variable arg_5ch

/* === pfs_stage2 @ entry 0xffffffffc0263970 body 0xffffffffc0263976 size 0xda (source key1.txt) === */
void fcn.ffffffffc0263976(int64_t arg1)
{
    int64_t iVar1;
    int64_t *piVar2;
    int64_t iVar3;
    
    if (arg1 == 0) {
        return;
    }
    piVar2 = *(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0x68);
    iVar1 = *(int64_t *)0xffffffffc028a670;
    if (piVar2 != (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68)) {
        do {
            if ((*(uint8_t *)((int64_t)piVar2 + -0x275) & 0x10) == 0) {
                iVar3 = piVar2[-99];
                if (*(int64_t *)(iVar3 + 8) == iVar3 + 8) {
code_r0xffffffffc02639f4:
                    sym.do_pfs_stage2.constprop.0(iVar3, arg1);
                    iVar1 = *(int64_t *)0xffffffffc028a670;
                }
            } else {
                iVar3 = *(int64_t *)(piVar2[0x15] + 0x60);
                if (*(int64_t *)(iVar3 + 0x40) == 0) {
                    *(int64_t *)(iVar3 + 0x40) = piVar2[0x15];
                }
                if (*(int64_t *)(iVar3 + 8) == iVar3 + 8) goto code_r0xffffffffc02639f4;
            }
            piVar2 = (int64_t *)*piVar2;
        } while (piVar2 != (int64_t *)(iVar1 + 0x68));
    }
    piVar2 = *(int64_t **)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
    if (piVar2 != (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28)) {
        do {
            sym.do_pfs_stage2.constprop.0(piVar2 + -1, arg1);
            piVar2 = (int64_t *)*piVar2;
        } while (piVar2 != (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28));
    }
    return;
}

/* === dstruct_init @ entry 0xffffffffc0240040 body 0xffffffffc0240046 size 0x27 (source key1.txt) === */
int32_t fcn.ffffffffc0240046(int64_t arg1)
{
    int32_t iVar1;
    
    iVar1 = sym.__dstruct_init(0);
    if (iVar1 == 0) {
        sym.dstruct_stage2(0, arg1);
    }
    return iVar1;
}

/* === __dstruct_init @ entry 0xffffffffc023f4b0 body 0xffffffffc023f4b6 size 0x1da (source key1.txt) === */
undefined8 fcn.ffffffffc023f4b6(int64_t arg1)
{
    int64_t *piVar1;
    code *pcVar2;
    int32_t iVar3;
    int64_t iVar4;
    undefined4 *puVar5;
    undefined4 *puVar6;
    undefined8 uVar7;
    int32_t iVar8;
    
    iVar8 = 0;
    puVar5 = (undefined4 *)0xffffffffc027e240;
    while( true ) {
        puVar6 = puVar5;
        if (arg1 != 0) {
            while (puVar6 = puVar5, (uint32_t)puVar5[8] <= *(uint32_t *)(arg1 + 0x10)) {
                piVar1 = *(int64_t **)(puVar5 + 2);
                iVar4 = sym.plit_0xffffffffc0240800(*puVar5);
                *piVar1 = iVar4;
                if (iVar4 == 0) {
                    if ((*(int64_t *)0xffffffffc028a670 != 0) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        LOCK();
                        piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 0x10);
                        *piVar1 = *piVar1 + 1;
                        UNLOCK();
                    }
                    iVar3 = func_0xffffffff81cf0ab0(0xffffffffc0277620, 0xffffffffc0294bc0);
                    if (iVar3 != 0) {
    // WARNING: Does not return
                        pcVar2 = (code *)invalidInstructionException();
                        (*pcVar2)();
                    }
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc02775e0, 0xffffffffc0294bc0);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0
                                      (0xffffffffc02978d0, 0xffffffffc0294bc0, iVar8, 
                                       *(undefined4 *)((int64_t)iVar8 * 0x30 + -0x3fd81da0), 
                                       *(undefined4 *)(arg1 + 0x10), 
                                       *(undefined4 *)((int64_t)iVar8 * 0x30 + -0x3fd81dc0));
                        }
                        LOCK();
                        piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar1 = *piVar1 + 1;
                        UNLOCK();
                    }
                    uVar7 = 0xffffffea;
                    goto code_r0xffffffffc023f587;
                }
                iVar8 = iVar8 + 1;
                puVar5 = puVar5 + 0xc;
                if (iVar8 == 0x32) {
                    return 0;
                }
            }
        }
        iVar4 = func_0xffffffff812dc640(*(undefined8 *)(puVar6 + 4), 0xdc0);
        if (iVar4 == 0) break;
        piVar1 = *(int64_t **)(puVar6 + 2);
        iVar8 = iVar8 + 1;
        puVar5 = puVar6 + 0xc;
        *piVar1 = iVar4;
        (**(code **)(puVar6 + 10))();
        iVar4 = *piVar1;
        sym.vs_add_gsv(*puVar6, iVar4, (uint64_t)(uint32_t)puVar6[6] + iVar4, puVar6[7]);
        if (iVar8 == 0x32) {
            return 0;
        }
    }
    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc02775a0, 0xffffffffc0294bc0);
        if (iVar8 != 0) {
            func_0xffffffff811545a0(0xffffffffc0297938, 0xffffffffc0294bc0);
        }
        LOCK();
        piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
    }
    uVar7 = 0xfffffff4;
code_r0xffffffffc023f587:
    sym.__dstruct_cleanup(arg1);
    return uVar7;
}

/* === __dstruct_cleanup @ entry 0xffffffffc023f450 body 0xffffffffc023f456 size 0x5d (source key1.txt) === */
void fcn.ffffffffc023f456(int64_t arg1)
{
    int64_t *piVar1;
    undefined4 *puVar2;
    
    puVar2 = (undefined4 *)0xffffffffc027e240;
    do {
        if ((arg1 == 0) || (*(uint32_t *)(arg1 + 0x10) < (uint32_t)puVar2[8])) {
            piVar1 = *(int64_t **)(puVar2 + 2);
            if (*piVar1 != 0) {
                func_0xffffffff812dc810();
                *piVar1 = 0;
                sym.vs_clean_gv(*puVar2);
            }
        }
        puVar2 = puVar2 + 0xc;
    } while (puVar2 != (undefined4 *)0xffffffffc027eba0);
    return;
}

// WARNING: Control flow encountered bad instruction data

void sym.pfs_module_exit(void)
{
    func_0xffffffff812dc810(*(undefined8 *)0xffffffffc02811a0);
    *(undefined8 *)0xffffffffc02811a0 = 0;
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

/* === dstruct_stage2 @ entry 0xffffffffc023f6f0 body 0xffffffffc023f6f6 size 0x94b (source extra) === */

void fcn.ffffffffc023f6f6(void)
{
    undefined8 uVar1;
    undefined8 uVar2;
    undefined8 uVar3;
    undefined8 uVar4;
    undefined8 uVar5;
    undefined8 uVar6;
    int64_t iVar7;
    int64_t iVar8;
    undefined8 *puVar9;
    
    iVar7 = *(int64_t *)0xffffffffc028a6c0;
    uVar3 = *(undefined8 *)0xffffffffc0226bd0;
    uVar2 = *(undefined8 *)0xffffffffc0226a68;
    uVar1 = *(undefined8 *)0xffffffffc0226a50;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6c0 + 0x30) = *(undefined8 *)0xffffffffc0226bd0;
    *(undefined8 *)(iVar7 + 0x10) = uVar1;
    *(undefined8 *)(iVar7 + 0x48) = 0xffffffffc0280760;
    *(undefined8 *)(iVar7 + 0x28) = uVar2;
    *(undefined4 *)(iVar7 + 0x50) = 1;
    *(undefined4 *)(iVar7 + 0x58) = 1;
    iVar7 = *(int64_t *)0xffffffffc0282588;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282588 + 0x30) = uVar3;
    *(undefined8 *)(iVar7 + 0x10) = uVar1;
    *(undefined8 *)(iVar7 + 0x48) = 0xffffffffc027ed40;
    *(undefined8 *)(iVar7 + 0x28) = uVar2;
    uVar1 = *(undefined8 *)0xffffffffc0226a00;
    *(undefined4 *)(iVar7 + 0x50) = 1;
    *(undefined4 *)(iVar7 + 0x58) = 1;
    puVar9 = *(undefined8 **)0xffffffffc028a6c8;
    **(undefined8 **)0xffffffffc028a6c8 = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226a10;
    puVar9[6] = 0xffffffffc02807c0;
    puVar9[2] = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226a20;
    *(undefined4 *)(puVar9 + 7) = 1;
    puVar9[4] = uVar1;
    *(undefined4 *)(puVar9 + 8) = 1;
    *(undefined4 *)(puVar9 + 9) = 1;
    iVar7 = *(int64_t *)0xffffffffc0282590;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282590 + 0x30) = 0xffffffffc027eda0;
    *(undefined8 *)(iVar7 + 0x20) = uVar1;
    *(undefined4 *)(iVar7 + 0x48) = 1;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a668 + 0xb8) = 0xffffffffc0280480;
    sym.init_fuse_super_ops();
    *(undefined8 *)(*(int64_t *)0xffffffffc028a660 + 0xb8) = 0xffffffffc02803c0;
    sym.init_fuse_super_ops_v2();
    *(undefined8 *)(*(int64_t *)0xffffffffc0282618 + 0x100) = 0xffffffffc027fe40;
    sym.init_fuse_dir_inode_ops();
    *(undefined8 *)(*(int64_t *)0xffffffffc0282608 + 0x100) = 0xffffffffc027fc00;
    sym.init_fuse_common_inode_ops();
    iVar8 = *(int64_t *)0xffffffffc028a690;
    iVar7 = *(int64_t *)0xffffffffc0282600;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282600 + 8) = *(undefined8 *)0xffffffffc0226848;
    uVar1 = *(undefined8 *)0xffffffffc02268a8;
    *(undefined8 *)(iVar7 + 0x100) = 0xffffffffc027fb00;
    *(undefined8 *)(iVar7 + 0x68) = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc02268b0;
    *(undefined8 *)(iVar7 + 0x140) = 0x100000001;
    *(undefined8 *)(iVar7 + 0x70) = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc02268b8;
    *(undefined4 *)(iVar7 + 0x10c) = 1;
    *(undefined8 *)(iVar7 + 0x78) = uVar1;
    uVar2 = *(undefined8 *)0xffffffffc0226828;
    *(undefined4 *)(iVar7 + 0x13c) = 1;
    iVar7 = *(int64_t *)0xffffffffc028a6a0;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6a0 + 0x30) = 0xffffffffc02805c0;
    uVar1 = *(undefined8 *)0xffffffffc0226820;
    *(undefined8 *)(iVar7 + 0x28) = uVar2;
    *(undefined8 *)(iVar7 + 0x20) = uVar1;
    *(undefined8 *)(iVar7 + 0x38) = 0x100000001;
    iVar7 = *(int64_t *)0xffffffffc028a698;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a698 + 0x30) = 0xffffffffc0281940;
    *(undefined8 *)(iVar8 + 0x30) = 0xffffffffc0281900;
    *(undefined4 *)(iVar7 + 0x10) = 0x4000;
    *(undefined8 *)(iVar7 + 0x20) = uVar1;
    *(undefined8 *)(iVar7 + 0x28) = uVar2;
    *(undefined8 *)(iVar7 + 0x38) = 0x100000001;
    iVar7 = *(int64_t *)0xffffffffc028a688;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a688 + 0x30) = 0xffffffffc0280580;
    *(undefined8 *)(iVar7 + 0x18) = 0xffffffffc021d190;
    *(undefined4 *)(iVar7 + 0x10) = 0x8000;
    *(undefined8 *)(iVar7 + 0x20) = uVar1;
    *(undefined8 *)(iVar7 + 0x28) = uVar2;
    *(undefined8 *)(iVar7 + 0x38) = 0x100000001;
    iVar7 = *(int64_t *)0xffffffffc028a680;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a680 + 0x20) = uVar1;
    *(undefined8 *)(iVar7 + 0x30) = 0xffffffffc0280540;
    *(undefined8 *)(iVar7 + 0x18) = 0xffffffffc021d190;
    *(undefined8 *)(iVar7 + 0x28) = uVar2;
    uVar1 = *(undefined8 *)0xffffffffc0226780;
    *(undefined8 *)(iVar7 + 0x38) = 0x100000001;
    *(undefined4 *)(iVar7 + 0x10) = 0x4000;
    puVar9 = *(undefined8 **)0xffffffffc0282628;
    **(undefined8 **)0xffffffffc0282628 = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc02267a0;
    puVar9[0x10] = 0xffffffffc027ff40;
    iVar7 = *(int64_t *)0xffffffffc02825e8;
    puVar9[4] = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226648;
    *(undefined4 *)(puVar9 + 0x11) = 1;
    *(undefined4 *)(puVar9 + 0x13) = 1;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282620 + 0x80) = 0xffffffffc0294d80;
    uVar2 = *(undefined8 *)0xffffffffc0226650;
    *(undefined8 *)(iVar7 + 0x108) = 0xffffffffc027f800;
    uVar5 = *(undefined8 *)0xffffffffc02266a8;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined8 *)(iVar7 + 0x114) = 0x100000001;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    iVar7 = *(int64_t *)0xffffffffc02825f0;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825f0 + 0x108) = 0xffffffffc027f920;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    uVar3 = *(undefined8 *)0xffffffffc0226658;
    *(undefined8 *)(iVar7 + 0x114) = 0x100000001;
    *(undefined8 *)(iVar7 + 0x18) = uVar3;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    iVar7 = *(int64_t *)0xffffffffc02825e0;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825e0 + 0x18) = uVar3;
    *(undefined8 *)(iVar7 + 0x108) = 0xffffffffc027f6e0;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined8 *)(iVar7 + 0x110) = 0x100000001;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    *(undefined4 *)(iVar7 + 0x118) = 1;
    iVar7 = *(int64_t *)0xffffffffc02825d8;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825d8 + 0x18) = uVar3;
    *(undefined8 *)(iVar7 + 0x108) = 0xffffffffc027f5c0;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined8 *)(iVar7 + 0x110) = 0x100000001;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    *(undefined4 *)(iVar7 + 0x118) = 1;
    iVar7 = *(int64_t *)0xffffffffc02825d0;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825d0 + 0x18) = uVar3;
    *(undefined8 *)(iVar7 + 0x108) = 0xffffffffc027f4a0;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined4 *)(iVar7 + 0x118) = 1;
    *(undefined4 *)(iVar7 + 0x110) = 1;
    iVar7 = *(int64_t *)0xffffffffc02825c8;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825c8 + 0x108) = 0xffffffffc027f380;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    uVar4 = *(undefined8 *)0xffffffffc0226688;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    uVar6 = *(undefined8 *)0xffffffffc02266b8;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined8 *)(iVar7 + 0x110) = 0x100000001;
    iVar7 = *(int64_t *)0xffffffffc02825c0;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825c0 + 0x108) = 0xffffffffc027f260;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined8 *)(iVar7 + 0x110) = 0x100000001;
    iVar7 = *(int64_t *)0xffffffffc0282598;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282598 + 0x108) = 0xffffffffc027ede0;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 0x48) = uVar4;
    *(undefined4 *)(iVar7 + 0x134) = 1;
    iVar7 = *(int64_t *)0xffffffffc02825b8;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825b8 + 0x108) = 0xffffffffc027f140;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 0x78) = uVar6;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined8 *)(iVar7 + 0x110) = 0x100000001;
    *(undefined4 *)(iVar7 + 0x148) = 1;
    iVar8 = *(int64_t *)0xffffffffc02825b0;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825b0 + 0x108) = 0xffffffffc027f020;
    *(undefined8 *)(iVar8 + 0x68) = uVar5;
    *(undefined4 *)(iVar8 + 0x140) = 1;
    *(undefined8 *)(iVar8 + 0x78) = uVar6;
    *(undefined8 *)(iVar8 + 8) = uVar1;
    iVar7 = *(int64_t *)0xffffffffc02825a8;
    *(undefined8 *)(iVar8 + 0x10) = uVar2;
    *(undefined8 *)(iVar8 + 0x110) = 0x100000001;
    *(undefined4 *)(iVar8 + 0x148) = 1;
    *(undefined8 *)(iVar7 + 0x108) = 0xffffffffc02812e0;
    *(undefined8 *)(iVar7 + 0x68) = uVar5;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined8 *)(iVar7 + 0x10) = uVar2;
    *(undefined4 *)(iVar7 + 0x114) = 1;
    iVar7 = *(int64_t *)0xffffffffc02825a0;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825a0 + 0x68) = uVar5;
    iVar8 = *(int64_t *)0xffffffffc0282610;
    *(undefined8 *)(iVar7 + 0x108) = 0xffffffffc02811c0;
    *(undefined8 *)(iVar7 + 0x18) = uVar3;
    *(undefined4 *)(iVar7 + 0x140) = 1;
    *(undefined4 *)(iVar7 + 0x118) = 1;
    *(undefined8 *)(iVar8 + 0x108) = 0xffffffffc027fd00;
    sym.init_fuse_dir_ops();
    *(undefined8 *)(*(int64_t *)0xffffffffc0282648 + 0x108) = 0xffffffffc02801e0;
    sym.init_fuse_file_ops();
    *(undefined8 *)(*(int64_t *)0xffffffffc0282640 + 0x108) = 0xffffffffc02800c0;
    sym.init_fuse_file_ops_v2();
    iVar7 = *(int64_t *)0xffffffffc02825f8;
    uVar1 = *(undefined8 *)0xffffffffc0226488;
    *(undefined8 *)(*(int64_t *)0xffffffffc02825f8 + 0xa0) = 0xffffffffc027fa40;
    *(undefined8 *)(iVar7 + 8) = uVar1;
    *(undefined4 *)(iVar7 + 0xac) = 1;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282638 + 0xa0) = 0xffffffffc0280020;
    sym.init_fuse_file_aops();
    puVar9 = *(undefined8 **)0xffffffffc0282630;
    uVar3 = *(undefined8 *)0xffffffffc02263c8;
    **(undefined8 **)0xffffffffc0282630 = *(undefined8 *)0xffffffffc0226420;
    uVar1 = *(undefined8 *)0xffffffffc0226428;
    puVar9[10] = 0xffffffffc027ffc0;
    puVar9[1] = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226430;
    puVar9[0xb] = 0x100000001;
    puVar9[2] = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226440;
    *(undefined4 *)(puVar9 + 0xc) = 1;
    puVar9[4] = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc02263a8;
    *(undefined4 *)(puVar9 + 0xd) = 1;
    iVar7 = *(int64_t *)0xffffffffc0282650;
    *(undefined8 *)(*(int64_t *)0xffffffffc0282650 + 8) = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc02263d8;
    *(undefined8 *)(iVar7 + 0x80) = 0xffffffffc0280300;
    *(undefined8 *)(iVar7 + 0x38) = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc02263e8;
    *(undefined8 *)(iVar7 + 0x28) = uVar3;
    *(undefined8 *)(iVar7 + 0x48) = uVar1;
    *(undefined4 *)(iVar7 + 0x8c) = 1;
    *(undefined4 *)(iVar7 + 0x98) = 1;
    *(undefined4 *)(iVar7 + 0xa0) = 1;
    *(undefined4 *)(iVar7 + 0xa8) = 1;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6a8 + 0xf0) = 0xffffffffc0281980;
    sym.init_virtio_fs_driver();
    *(undefined8 *)(*(int64_t *)0xffffffffc028a700 + 0x108) = 0xffffffffc0280d60;
    sym.init_vduse_fops();
    *(undefined8 *)(*(int64_t *)0xffffffffc028a738 + 0x108) = 0xffffffffc0280f20;
    sym.init_vduse_dev_fops();
    iVar7 = *(int64_t *)0xffffffffc028a6e8;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6e8 + 0x80) = 0xffffffffc0280b40;
    *(undefined8 *)(iVar7 + 0x28) = uVar3;
    *(undefined4 *)(iVar7 + 0x98) = 2;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a708 + 0x88) = 0xffffffffc0280e80;
    sym.init_vduse_virtio_cfg_ops();
    iVar7 = *(int64_t *)0xffffffffc028a740;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a740 + 8) = *(undefined8 *)0xffffffffc0226108;
    uVar1 = *(undefined8 *)0xffffffffc0226110;
    *(undefined8 *)(iVar7 + 200) = 0xffffffffc0281040;
    *(undefined8 *)(iVar7 + 0x10) = uVar1;
    *(undefined8 *)(iVar7 + 0x48) = *(undefined8 *)0xffffffffc0226148;
    *(undefined8 *)(iVar7 + 0x50) = *(undefined8 *)0xffffffffc0226150;
    *(undefined8 *)(iVar7 + 0x58) = *(undefined8 *)0xffffffffc0226158;
    *(undefined8 *)(iVar7 + 0x60) = *(undefined8 *)0xffffffffc0226160;
    puVar9 = *(undefined8 **)0xffffffffc028a730;
    uVar1 = *(undefined8 *)0xffffffffc0226380;
    (*(undefined8 **)0xffffffffc028a730)[3] = 0x100000001;
    *puVar9 = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226388;
    puVar9[2] = 0xffffffffc0280f10;
    puVar9[1] = uVar1;
    puVar9 = *(undefined8 **)0xffffffffc028a728;
    uVar1 = *(undefined8 *)0xffffffffc02260c0;
    (*(undefined8 **)0xffffffffc028a728)[6] = 0xffffffffc0281ae0;
    *puVar9 = uVar1;
    *(undefined4 *)(puVar9 + 7) = 1;
    iVar7 = *(int64_t *)0xffffffffc028a720;
    *(undefined2 *)(*(int64_t *)0xffffffffc028a720 + 8) = 0x80;
    uVar2 = *(undefined8 *)0xffffffffc02260b8;
    *(undefined8 *)(iVar7 + 0x20) = 0xffffffffc0281ac0;
    *(undefined8 *)(iVar7 + 0x18) = uVar2;
    *(undefined4 *)(iVar7 + 0x2c) = 1;
    iVar7 = *(int64_t *)0xffffffffc028a718;
    *(undefined2 *)(*(int64_t *)0xffffffffc028a718 + 8) = 0x1a4;
    uVar1 = *(undefined8 *)0xffffffffc02260b0;
    *(undefined8 *)(iVar7 + 0x28) = 0x100000001;
    *(undefined8 *)(iVar7 + 0x20) = 0xffffffffc0281aa0;
    *(undefined8 *)(iVar7 + 0x18) = uVar2;
    *(undefined8 *)(iVar7 + 0x10) = uVar1;
    iVar7 = *(int64_t *)0xffffffffc028a710;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a710 + 0x28) = 0x100000001;
    *(undefined8 *)(iVar7 + 0x18) = uVar2;
    uVar2 = *(undefined8 *)0xffffffffc0226698;
    *(undefined8 *)(iVar7 + 0x10) = uVar1;
    uVar1 = *(undefined8 *)0xffffffffc0226bd0;
    *(undefined8 *)(iVar7 + 0x20) = 0xffffffffc0281a80;
    *(undefined2 *)(iVar7 + 8) = 0x1a4;
    iVar7 = *(int64_t *)0xffffffffc028a6d8;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6d8 + 0x108) = 0xffffffffc0280900;
    *(undefined8 *)(iVar7 + 0x78) = uVar6;
    *(undefined8 *)(iVar7 + 0x58) = uVar2;
    *(undefined4 *)(iVar7 + 0x13c) = 2;
    *(undefined4 *)(iVar7 + 0x148) = 1;
    puVar9 = *(undefined8 **)0xffffffffc028a6e0;
    (*(undefined8 **)0xffffffffc028a6e0)[0x21] = 0xffffffffc0280a20;
    *puVar9 = uVar1;
    puVar9 = *(undefined8 **)0xffffffffc028a6e0;
    (*(undefined8 **)0xffffffffc028a6e0)[0xf] = uVar6;
    puVar9[0xb] = uVar2;
    *(undefined4 *)((int64_t)puVar9 + 0x13c) = 2;
    *(undefined4 *)(puVar9 + 0x29) = 1;
    iVar7 = *(int64_t *)0xffffffffc028a6f8;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6f8 + 0x80) = 0xffffffffc0280ce0;
    *(undefined8 *)(iVar7 + 0x28) = uVar3;
    *(undefined4 *)(iVar7 + 0x98) = 2;
    iVar7 = *(int64_t *)0xffffffffc028a6f0;
    *(undefined8 *)(*(int64_t *)0xffffffffc028a6f0 + 0x108) = 0xffffffffc0280bc0;
    *(undefined8 *)(iVar7 + 0x58) = uVar2;
    *(undefined4 *)(iVar7 + 0x13c) = 2;
    *(undefined8 *)(iVar7 + 0x78) = uVar6;
    *(undefined4 *)(iVar7 + 0x148) = 1;
    return;
}

/* === fuse_init @ entry 0xffffffffc0259690 body 0xffffffffc0259696 size 0x97 (source key1.txt) === */
int32_t fcn.ffffffffc0259696(void)
{
    int64_t *piVar1;
    int32_t iVar2;
    int32_t iVar3;
    
    sym.sanitize_global_limit(0xffffffffc028265c);
    sym.sanitize_global_limit(0xffffffffc0282658);
    iVar2 = func_0xffffffff8138ff70(*(undefined8 *)0xffffffffc0282588);
    if ((((iVar2 != 0) && (2 < *(uint32_t *)0xffffffffc0277788)) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc0279b40, 0xffffffffc0295440);
        if (iVar3 != 0) {
            func_0xffffffff811545a0(0xffffffffc02997b0, 0xffffffffc0295440);
        }
        LOCK();
        piVar1 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
    }
    return iVar2;
}

// WARNING: [rz-ghidra] Removing arg arg_488h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_16bh because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_3e0h because it doesn't fit into ProtoModel

/* === fuse_upgrade @ entry 0xffffffffc0259750 body 0xffffffffc0259756 size 0xc73 (source key2.txt) === */
undefined8
fcn.ffffffffc0259756(int64_t arg1, int64_t arg2, int64_t arg_8h, int64_t arg_10h, int64_t arg_68h, int64_t arg_70h)
{
    int64_t *piVar1;
    int64_t *piVar2;
    int64_t iVar3;
    uint8_t uVar4;
    int32_t iVar5;
    uint32_t uVar6;
    undefined8 uVar7;
    int64_t iVar8;
    int64_t *piVar9;
    undefined8 *puVar10;
    undefined8 extraout_RDX;
    uint32_t uVar11;
    int64_t iVar12;
    int64_t var_38h;
    
    iVar8 = *(int64_t *)0xffffffffc028a670;
    uVar11 = *(uint32_t *)(arg1 + 0x10);
    piVar1 = *(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0x68);
    piVar9 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
    if (piVar9 == piVar1) {
        if (0x75c4 < uVar11) goto code_r0xffffffffc025992d;
code_r0xffffffffc0259afa:
        uVar7 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd8, 0xdc0, 0x80);
        *(undefined8 *)(iVar8 + 0xe8) = uVar7;
        iVar8 = *(int64_t *)0xffffffffc028a670;
        if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0) {
code_r0xffffffffc0259f71:
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (iVar8 != 0)) && (*(int64_t *)(iVar8 + 0xe8) != 0)) {
                iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279a40, 0xffffffffc0295430);
                if (iVar5 != 0) {
                    func_0xffffffff811545a0
                              (0xffffffffc02998f8, *(undefined4 *)(arg1 + 0x10), *(undefined4 *)(arg2 + 0x10), 
                               0xfffffff4);
                }
                LOCK();
                piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar9 = *piVar9 + 1;
                UNLOCK();
            }
            return 0xfffffff4;
        }
        piVar9 = *(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0x68);
        if ((int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68) != piVar9) {
            do {
                iVar8 = func_0xffffffff812d8fb0(0x80, 8);
                piVar9[0x16] = iVar8;
                if (iVar8 == 0) {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279940, 0xffffffffc02953f0);
                        if (iVar5 != 0) {
                            func_0xffffffff811545a0(0xffffffffc0299938, 0xffffffffc02953f0);
                        }
code_r0xffffffffc0259ece:
                        LOCK();
                        piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar9 = *piVar9 + 1;
                        UNLOCK();
                    }
code_r0xffffffffc0259ee9:
                    func_0xffffffff812dc810(*(undefined8 *)(*(int64_t *)0xffffffffc028a670 + 0xe8));
                    iVar8 = *(int64_t *)0xffffffffc028a670;
                    piVar9 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
                    piVar1 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
                    *(undefined8 *)(*(int64_t *)0xffffffffc028a670 + 0xe8) = 0;
                    piVar2 = (int64_t *)*piVar9;
                    if ((int64_t *)*piVar9 != piVar1) {
                        do {
                            if (piVar2[0x16] != 0) {
                                func_0xffffffff812d8020();
                            }
                            piVar2[0x16] = 0;
                            if (piVar2[0x17] != 0) {
                                func_0xffffffff812d8020();
                            }
                            iVar8 = *(int64_t *)0xffffffffc028a670;
                            piVar9 = (int64_t *)*piVar2;
                            piVar2[0x17] = 0;
                            piVar2 = piVar9;
                        } while (piVar9 != (int64_t *)(iVar8 + 0x68));
                    }
                    goto code_r0xffffffffc0259f71;
                }
                iVar8 = func_0xffffffff812d8fb0(0x80, 8);
                piVar9[0x17] = iVar8;
                if (iVar8 == 0) {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279900, 0xffffffffc02953f0);
                        if (iVar5 != 0) {
                            func_0xffffffff811545a0(0xffffffffc0299970, 0xffffffffc02953f0);
                        }
                        goto code_r0xffffffffc0259ece;
                    }
                    goto code_r0xffffffffc0259ee9;
                }
                sym.fy(piVar9[0x16]);
                sym.fy(piVar9[0x17]);
                piVar9 = (int64_t *)*piVar9;
            } while (piVar9 != (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68));
        }
        uVar11 = *(uint32_t *)(arg1 + 0x10);
        iVar8 = *(int64_t *)0xffffffffc028a670;
    } else {
        do {
            if (*(uint32_t *)(arg1 + 0x10) < 0x75a0) {
                piVar1[0x13] = piVar1[-0x6f];
            }
            uVar4 = *(uint8_t *)((int64_t)piVar1 + -0x275) & 0x10;
            if (*(uint32_t *)(arg2 + 0x10) < 0x75b1) {
                if (uVar4 != 0) {
                    if (*(uint32_t *)0xffffffffc0277788 < 3) {
                        return 0xffffffa1;
                    }
                    if (iVar8 == 0) {
                        return 0xffffffa1;
                    }
                    if (*(int64_t *)(iVar8 + 0xe8) == 0) {
                        return 0xffffffa1;
                    }
                    iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279b00, 0xffffffffc0295430);
                    if (iVar5 != 0) {
                        func_0xffffffff811545a0(0xffffffffc02997e8, *(undefined4 *)(arg2 + 0x10), piVar1 + -0x7c);
                    }
                    goto code_r0xffffffffc025a0b0;
                }
code_r0xffffffffc0259796:
                if (piVar1[-99] == 0) {
                    if (*(uint32_t *)0xffffffffc0277788 < 3) {
                        return 0xffffffa1;
                    }
                    if (iVar8 == 0) {
                        return 0xffffffa1;
                    }
                    if (*(int64_t *)(iVar8 + 0xe8) == 0) {
                        return 0xffffffa1;
                    }
                    iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279ac0, 0xffffffffc0295430);
                    if (iVar5 != 0) {
                        func_0xffffffff811545a0(0xffffffffc0299848, piVar1 + -0x7c);
                    }
code_r0xffffffffc025a0b0:
                    LOCK();
                    piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                    *piVar9 = *piVar9 + 1;
                    UNLOCK();
                    return 0xffffffa1;
                }
            } else if (uVar4 == 0) goto code_r0xffffffffc0259796;
            piVar1 = (int64_t *)*piVar1;
        } while (piVar9 != piVar1);
        uVar11 = *(uint32_t *)(arg1 + 0x10);
        if (uVar11 < 0x75c5) {
            piVar1 = *(int64_t **)(iVar8 + 0x68);
            if (piVar9 == piVar1) goto code_r0xffffffffc0259afa;
            do {
                if ((*(uint8_t *)((int64_t)piVar1 + -0x275) & 0x10) != 0) {
                    iVar3 = piVar1[0x15];
                    if (iVar3 == 0) {
                        if (((2 < *(uint32_t *)0xffffffffc0277788) && (iVar8 != 0)) && (*(int64_t *)(iVar8 + 0xe8) != 0)
                           ) {
                            iVar5 = func_0xffffffff81cf0ab0(0xffffffffc02799c0, 0xffffffffc0295410);
                            if (iVar5 != 0) {
                                func_0xffffffff811545a0(0xffffffffc0299880, piVar1 + -0x7c, (int32_t)piVar1[2]);
                            }
                            LOCK();
                            piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                            *piVar9 = *piVar9 + 1;
                            UNLOCK();
                            iVar8 = *(int64_t *)0xffffffffc028a670;
                        }
                        uVar7 = 0xffffffea;
                    } else {
                        *(undefined4 *)(iVar3 + 0x70) = 2;
                        iVar12 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fc08, 0xdc0, 0x2000);
                        *(int64_t *)(iVar3 + 0x68) = iVar12;
                        if (iVar12 != 0) {
                            uVar11 = 0;
                            iVar8 = *(int64_t *)0xffffffffc028a670;
                            if (*(int32_t *)(iVar3 + 0x70) != 0) {
                                while( true ) {
                                    iVar8 = (int64_t)(int32_t)uVar11;
                                    uVar11 = uVar11 + 1;
                                    sym.fuse_bg_token_init(iVar12 + iVar8 * 0x1000, iVar3);
                                    *(int32_t *)(*(int64_t *)(iVar3 + 0x68) + 0xc2c + iVar8 * 0x1000) =
                                         (int32_t)piVar1[-0x59];
                                    iVar8 = *(int64_t *)0xffffffffc028a670;
                                    if (*(uint32_t *)(iVar3 + 0x70) <= uVar11) break;
                                    iVar12 = *(int64_t *)(iVar3 + 0x68);
                                }
                            }
                            goto code_r0xffffffffc025980d;
                        }
                        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                            iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279980, 0xffffffffc0295410);
                            if (iVar5 != 0) {
                                func_0xffffffff811545a0(0xffffffffc02998c0, 0xffffffffc0295410);
                            }
                            LOCK();
                            piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                            *piVar9 = *piVar9 + 1;
                            UNLOCK();
                        }
                        uVar7 = 0xfffffff4;
                        iVar8 = *(int64_t *)0xffffffffc028a670;
                    }
                    piVar9 = *(int64_t **)(iVar8 + 0x68);
                    if (piVar9 != (int64_t *)(iVar8 + 0x68)) {
                        do {
                            if (((*(uint8_t *)((int64_t)piVar9 + -0x275) & 0x10) != 0) &&
                               (iVar3 = piVar9[0x15], iVar3 != 0)) {
                                func_0xffffffff812dc810(*(undefined8 *)(iVar3 + 0x68));
                                *(undefined8 *)(iVar3 + 0x68) = 0;
                                iVar8 = *(int64_t *)0xffffffffc028a670;
                            }
                            piVar9 = (int64_t *)*piVar9;
                        } while (piVar9 != (int64_t *)(iVar8 + 0x68));
                    }
                    if (*(uint32_t *)0xffffffffc0277788 < 3) {
                        return uVar7;
                    }
                    if (iVar8 == 0) {
                        return uVar7;
                    }
                    if (*(int64_t *)(iVar8 + 0xe8) == 0) {
                        return uVar7;
                    }
                    iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279a80, 0xffffffffc0295430);
                    goto joined_r0xffffffffc025a06c;
                }
code_r0xffffffffc025980d:
                piVar1 = (int64_t *)*piVar1;
            } while (piVar1 != (int64_t *)(iVar8 + 0x68));
            uVar11 = *(uint32_t *)(arg1 + 0x10);
        }
code_r0xffffffffc025992d:
        if (uVar11 < 0x75c8) goto code_r0xffffffffc0259afa;
    }
    if (uVar11 < 0x75c9) {
        piVar9 = (int64_t *)(iVar8 + 0x68);
        piVar1 = *(int64_t **)(iVar8 + 0x68);
        if (piVar9 == *(int64_t **)(iVar8 + 0x68)) goto code_r0xffffffffc0259d1a;
        do {
            piVar2 = (int64_t *)*piVar1;
            *(undefined4 *)(piVar1 + 0x18) = 0;
            piVar1 = piVar2;
        } while (piVar9 != piVar2);
        uVar11 = *(uint32_t *)(arg1 + 0x10);
    }
    if (0x75cf < uVar11) {
        return 0;
    }
    piVar1 = *(int64_t **)(iVar8 + 0x68);
    piVar9 = (int64_t *)(iVar8 + 0x68);
    if (piVar9 != piVar1) {
        do {
            iVar3 = piVar1[0x15];
            if (((((*(uint8_t *)((int64_t)piVar1 + -0x275) & 0x10) != 0) && (iVar3 != 0)) &&
                (iVar12 = *(int64_t *)(iVar3 + 0x68), iVar12 != 0)) && (*(int32_t *)(iVar3 + 0x70) != 0)) {
                uVar11 = 0;
                while( true ) {
                    iVar12 = iVar12 + (int64_t)(int32_t)uVar11 * 0x1000;
                    func_0xffffffff81d12960();
                    iVar8 = iVar12 + 0x10;
                    iVar5 = 0;
                    do {
                        if (*(int64_t *)(iVar12 + (int64_t)iVar5 * 0x18 + 0x10) != iVar8) {
                            func_0xffffffff81d12a00(iVar12 + 8);
                            if (*(uint32_t *)0xffffffffc0277788 < 3) {
                                return 0xfffffff0;
                            }
                            if (*(int64_t *)0xffffffffc028a670 == 0) {
                                return 0xfffffff0;
                            }
                            if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0) {
                                return 0xfffffff0;
                            }
                            iVar5 = func_0xffffffff81cf0ab0(0xffffffffc02798c0, 0xffffffffc02953d0);
                            if (iVar5 != 0) {
                                func_0xffffffff811545a0
                                          (0xffffffffc02999a8, piVar1 + -0x7c, uVar11, *(undefined4 *)(arg1 + 0x10), 
                                           *(undefined4 *)(arg2 + 0x10));
                            }
                            LOCK();
                            piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                            *piVar9 = *piVar9 + 1;
                            UNLOCK();
                            uVar7 = 0xfffffff0;
                            goto code_r0xffffffffc0259a8c;
                        }
                        iVar5 = iVar5 + 1;
                        iVar8 = iVar8 + 0x18;
                    } while (iVar5 != 0x80);
                    func_0xffffffff81d12a00(iVar12 + 8);
                    uVar11 = uVar11 + 1;
                    iVar8 = *(int64_t *)0xffffffffc028a670;
                    if (*(uint32_t *)(iVar3 + 0x70) <= uVar11) break;
                    iVar12 = *(int64_t *)(iVar3 + 0x68);
                }
            }
            piVar1 = (int64_t *)*piVar1;
            piVar2 = (int64_t *)(iVar8 + 0x68);
        } while (piVar2 != piVar1);
        piVar9 = *(int64_t **)(iVar8 + 0x68);
        if (piVar2 != piVar9) {
            do {
                piVar1 = (int64_t *)*piVar9;
                piVar9[0x1a] = 0;
                piVar9[0x1b] = 0;
                piVar9 = piVar1;
            } while (piVar2 != piVar1);
            piVar9 = *(int64_t **)(iVar8 + 0x68);
            piVar1 = piVar9;
            if (piVar2 != piVar9) {
                do {
                    iVar8 = func_0xffffffff812d8fb0(4, 4);
                    piVar1[0x1a] = iVar8;
                    if (iVar8 == 0) {
                        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc025a26d;
                        iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279880, 0xffffffffc02953d0);
                        if (iVar5 != 0) {
                            func_0xffffffff811545a0(0xffffffffc0299a10, 0xffffffffc02953d0);
                        }
code_r0xffffffffc025a252:
                        LOCK();
                        piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar9 = *piVar9 + 1;
                        UNLOCK();
code_r0xffffffffc025a26d:
                        piVar9 = *(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0x68);
                        if ((int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68) != piVar9) {
                            do {
                                if (piVar9[0x1b] != 0) {
                                    func_0xffffffff812d8020();
                                    piVar9[0x1b] = 0;
                                }
                                if (piVar9[0x1a] != 0) {
                                    func_0xffffffff812d8020();
                                    piVar9[0x1a] = 0;
                                }
                                piVar9 = (int64_t *)*piVar9;
                            } while (piVar9 != (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68));
                        }
                        uVar7 = 0xfffffff4;
code_r0xffffffffc0259a8c:
                        if (*(uint32_t *)0xffffffffc0277788 < 3) {
                            return uVar7;
                        }
                        if (*(int64_t *)0xffffffffc028a670 == 0) {
                            return uVar7;
                        }
                        if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0) {
                            return uVar7;
                        }
                        iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279a00, 0xffffffffc0295430);
joined_r0xffffffffc025a06c:
                        if (iVar5 != 0) {
                            func_0xffffffff811545a0
                                      (0xffffffffc02998f8, *(undefined4 *)(arg1 + 0x10), *(undefined4 *)(arg2 + 0x10), 
                                       uVar7);
                        }
                        LOCK();
                        piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar9 = *piVar9 + 1;
                        UNLOCK();
                        return uVar7;
                    }
                    iVar5 = 0;
                    while (uVar11 = func_0xffffffff81712350
                                              (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, (int64_t)iVar5),
                          uVar11 < *(uint32_t *)0xffffffff82b73430) {
                        iVar5 = uVar11 + 1;
                        *(undefined4 *)(piVar1[0x1a] + *(int64_t *)((int64_t)(int32_t)uVar11 * 8 + -0x7dcb2280)) = 0;
                    }
                    iVar8 = func_0xffffffff812d8fb0(0x10, 8);
                    piVar1[0x1b] = iVar8;
                    if (iVar8 == 0) {
                        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc025a26d;
                        iVar5 = func_0xffffffff81cf0ab0(0xffffffffc0279840, 0xffffffffc02953d0);
                        if (iVar5 != 0) {
                            func_0xffffffff811545a0(0xffffffffc0299a50, 0xffffffffc02953d0);
                        }
                        goto code_r0xffffffffc025a252;
                    }
                    iVar5 = 0;
                    uVar11 = *(uint32_t *)0xffffffff82b73430;
                    while (uVar6 = func_0xffffffff81712350(0xffffffff82b732a0, uVar11, (int64_t)iVar5),
                          uVar11 = *(uint32_t *)0xffffffff82b73430, uVar6 < *(uint32_t *)0xffffffff82b73430) {
                        iVar5 = uVar6 + 1;
                        puVar10 = (undefined8 *)(piVar1[0x1b] + *(int64_t *)((int64_t)(int32_t)uVar6 * 8 + -0x7dcb2280))
                        ;
                        *puVar10 = 0;
                        puVar10[1] = 0;
                    }
                    piVar1 = (int64_t *)*piVar1;
                    piVar9 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
                    iVar8 = *(int64_t *)0xffffffffc028a670;
                } while (piVar9 != piVar1);
            }
        }
    }
code_r0xffffffffc0259d1a:
    piVar1 = *(int64_t **)(iVar8 + 0x68);
    if (piVar9 != *(int64_t **)(iVar8 + 0x68)) {
        do {
            if ((int32_t)piVar1[-0x4e] != 0) {
                LOCK();
                *(int32_t *)(piVar1[0x1a] + *(int64_t *)0xffffffff8234dd80) =
                     *(int32_t *)(piVar1[0x1a] + *(int64_t *)0xffffffff8234dd80) + (int32_t)piVar1[-0x4e];
                UNLOCK();
                iVar8 = *(int64_t *)0xffffffffc028a670;
            }
            piVar9 = (int64_t *)*piVar1;
            *(undefined4 *)(piVar1 + -0x4e) = 0;
            piVar1 = piVar9;
        } while ((int64_t *)(iVar8 + 0x68) != piVar9);
        piVar9 = *(int64_t **)(iVar8 + 0x68);
        if ((int64_t *)(iVar8 + 0x68) != piVar9) {
            do {
                iVar3 = piVar9[0x15];
                if (((((*(uint8_t *)((int64_t)piVar9 + -0x275) & 0x10) != 0) && (iVar3 != 0)) &&
                    (iVar12 = *(int64_t *)(iVar3 + 0x68), iVar12 != 0)) && (*(int32_t *)(iVar3 + 0x70) != 0)) {
                    uVar11 = 0;
                    while( true ) {
                        iVar12 = iVar12 + (int64_t)(int32_t)uVar11 * 0x1000;
                        func_0xffffffff81d12960(iVar12 + 8);
                        iVar5 = *(int32_t *)(iVar12 + 0xc44);
                        if ((*(int32_t *)(iVar12 + 0xc28) != 0) || ((*(uint8_t *)(iVar12 + 0xc30) & 1) != 0)) {
                            func_0xffffffff811545a0
                                      (0xffffffffc0299a80, *(int32_t *)(iVar12 + 0xc28), *(undefined4 *)(iVar12 + 0xc2c)
                                       , *(uint8_t *)(iVar12 + 0xc30) & 1);
                        }
                        *(undefined4 *)(iVar12 + 0xc3c) = 0;
                        *(undefined4 *)(iVar12 + 0xc40) = 0;
                        *(undefined4 *)(iVar12 + 0xc44) = 0;
                        func_0xffffffff81d12a00(iVar12 + 8);
                        if ((iVar5 != 0) && ((int32_t)extraout_RDX == 0)) {
                            func_0xffffffff8113a830(iVar12 + 0xc10, 3, extraout_RDX, 0);
                        }
                        uVar11 = uVar11 + 1;
                        iVar8 = *(int64_t *)0xffffffffc028a670;
                        if (*(uint32_t *)(iVar3 + 0x70) <= uVar11) break;
                        iVar12 = *(int64_t *)(iVar3 + 0x68);
                    }
                }
                piVar9 = (int64_t *)*piVar9;
            } while (piVar9 != (int64_t *)(iVar8 + 0x68));
        }
    }
    return 0;
}

// WARNING: [rz-ghidra] Removing arg arg_104h because it doesn't fit into ProtoModel

/* === fuse_degrade @ entry 0xffffffffc025a3d0 body 0xffffffffc025a3d6 size 0x306 (source key1.txt) === */
void fcn.ffffffffc025a3d6(undefined8 placeholder_0, int64_t arg2, int64_t arg_68h)
{
    undefined8 *puVar1;
    int64_t iVar2;
    int64_t *piVar3;
    int32_t iVar4;
    int64_t *piVar5;
    int64_t *piVar6;
    int64_t iVar7;
    int32_t iVar8;
    int64_t iVar9;
    uint32_t uVar10;
    
    uVar10 = *(uint32_t *)(arg2 + 0x10);
    piVar5 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
    iVar7 = *(int64_t *)0xffffffffc028a670;
    if (uVar10 < 0x75d0) {
        piVar6 = *(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0x68);
        piVar5 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
        if (piVar6 != piVar5) {
            do {
                iVar2 = piVar6[0x15];
                if (((((*(uint8_t *)((int64_t)piVar6 + -0x275) & 0x10) != 0) && (iVar2 != 0)) &&
                    (iVar9 = *(int64_t *)(iVar2 + 0x68), iVar9 != 0)) && (*(int32_t *)(iVar2 + 0x70) != 0)) {
                    uVar10 = 0;
                    while( true ) {
                        iVar9 = iVar9 + (int64_t)(int32_t)uVar10 * 0x1000;
                        func_0xffffffff81d12960(iVar9 + 8);
                        *(undefined4 *)(iVar9 + 0xc28) = *(undefined4 *)(iVar9 + 0xc40);
                        *(uint8_t *)(iVar9 + 0xc30) =
                             *(uint8_t *)(iVar9 + 0xc30) & 0xfe | *(int32_t *)(iVar9 + 0xc44) != 0;
                        func_0xffffffff81d12a00(iVar9 + 8);
                        uVar10 = uVar10 + 1;
                        iVar7 = *(int64_t *)0xffffffffc028a670;
                        if (*(uint32_t *)(iVar2 + 0x70) <= uVar10) break;
                        iVar9 = *(int64_t *)(iVar2 + 0x68);
                    }
                }
                piVar6 = (int64_t *)*piVar6;
                piVar5 = (int64_t *)(iVar7 + 0x68);
            } while (piVar5 != piVar6);
            piVar6 = *(int64_t **)(iVar7 + 0x68);
            if (piVar5 != piVar6) {
                do {
                    iVar7 = piVar6[0x1a];
                    if (iVar7 == 0) {
                        *(undefined4 *)(piVar6 + -0x4e) = 0;
                    } else {
                        iVar8 = 0;
                        iVar4 = 0;
                        while (uVar10 = func_0xffffffff81712350
                                                  (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, (int64_t)iVar4),
                              uVar10 < *(uint32_t *)0xffffffff82b73430) {
                            iVar4 = uVar10 + 1;
                            iVar8 = iVar8 + *(int32_t *)
                                             (*(int64_t *)((int64_t)(int32_t)uVar10 * 8 + -0x7dcb2280) + iVar7);
                        }
                        *(int32_t *)(piVar6 + -0x4e) = iVar8;
                        if (piVar6[0x1a] != 0) {
                            func_0xffffffff812d8020();
                            piVar6[0x1a] = 0;
                        }
                    }
                    if (piVar6[0x1b] != 0) {
                        func_0xffffffff812d8020();
                        piVar6[0x1b] = 0;
                    }
                    piVar6 = (int64_t *)*piVar6;
                    piVar5 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
                    iVar7 = *(int64_t *)0xffffffffc028a670;
                } while (piVar6 != piVar5);
            }
            uVar10 = *(uint32_t *)(arg2 + 0x10);
        }
        if (uVar10 < 0x75c8) {
            func_0xffffffff812dc810(*(undefined8 *)(iVar7 + 0xe8));
            puVar1 = (undefined8 *)(*(int64_t *)0xffffffffc028a670 + 0x68);
            piVar5 = (int64_t *)(*(int64_t *)0xffffffffc028a670 + 0x68);
            *(undefined8 *)(*(int64_t *)0xffffffffc028a670 + 0xe8) = 0;
            piVar6 = (int64_t *)*puVar1;
            if (piVar5 == (int64_t *)*puVar1) {
                return;
            }
            do {
                if (piVar6[0x16] != 0) {
                    func_0xffffffff812d8020();
                }
                piVar6[0x16] = 0;
                if (piVar6[0x17] != 0) {
                    func_0xffffffff812d8020();
                }
                iVar7 = *(int64_t *)0xffffffffc028a670;
                piVar3 = (int64_t *)*piVar6;
                piVar6[0x17] = 0;
                piVar5 = (int64_t *)(iVar7 + 0x68);
                piVar6 = piVar3;
            } while (piVar5 != piVar3);
            piVar6 = *(int64_t **)(iVar7 + 0x68);
            if (*(uint32_t *)(arg2 + 0x10) < 0x75c5) {
                if (piVar5 == piVar6) {
                    return;
                }
                do {
                    if (((*(uint8_t *)((int64_t)piVar6 + -0x275) & 0x10) != 0) && (iVar2 = piVar6[0x15], iVar2 != 0)) {
                        func_0xffffffff812dc810(*(undefined8 *)(iVar2 + 0x68));
                        *(undefined8 *)(iVar2 + 0x68) = 0;
                        iVar7 = *(int64_t *)0xffffffffc028a670;
                    }
                    piVar6 = (int64_t *)*piVar6;
                    piVar5 = (int64_t *)(iVar7 + 0x68);
                } while (piVar5 != piVar6);
            }
        }
    }
    for (piVar6 = *(int64_t **)(iVar7 + 0x68); piVar5 != piVar6; piVar6 = (int64_t *)*piVar6) {
        if (*(uint32_t *)(arg2 + 0x10) < 0x75a0) {
            piVar6[-0x6f] = piVar6[0x13];
        }
    }
    return;
}

/* === fuse_gvs_init @ entry 0xffffffffc0258c00 body 0xffffffffc0258c06 size 0x855 (source key2.txt) === */
int32_t fcn.ffffffffc0258c06(void)
{
    undefined8 uVar1;
    int32_t iVar2;
    int32_t iVar3;
    int64_t *piVar4;
    int64_t iVar5;
    int64_t *piVar6;
    
    piVar4 = (int64_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbe0, 0xdc0, 0x100);
    if (piVar4 == (int64_t *)0x0) {
        *(int64_t **)0xffffffffc028a670 = piVar4;
        return -0xc;
    }
    *(int64_t **)0xffffffffc028a670 = piVar4;
    iVar5 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd8, 0xdc0, 0x80);
    piVar4[0x1d] = iVar5;
    piVar4 = *(int64_t **)0xffffffffc028a670;
    if ((*(int64_t **)0xffffffffc028a670)[0x1d] == 0) {
        iVar2 = -0xc;
    } else {
        iVar5 = func_0xffffffff812cf470(0xffffffffc02ae61e, 0xcc0);
        *piVar4 = iVar5;
        piVar4 = *(int64_t **)0xffffffffc028a670;
        iVar5 = func_0xffffffff812cf470(0xffffffffc02ae61f, 0xcc0);
        piVar4[1] = iVar5;
        piVar4 = *(int64_t **)0xffffffffc028a670;
        iVar5 = func_0xffffffff812cf470(0xffffffffc02ae637, 0xcc0);
        piVar4[2] = iVar5;
        piVar4 = *(int64_t **)0xffffffffc028a670;
        if (((**(int64_t **)0xffffffffc028a670 == 0) || ((*(int64_t **)0xffffffffc028a670)[1] == 0)) ||
           ((*(int64_t **)0xffffffffc028a670)[2] == 0)) {
            iVar2 = -0xc;
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
               ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279e00, 0xffffffffc0295468);
joined_r0xffffffffc0259060:
                if (iVar2 != 0) {
                    func_0xffffffff811545a0(0xffffffffc0299620, 0xffffffffc0295468);
                }
code_r0xffffffffc0259062:
                LOCK();
                *(int64_t *)((*(int64_t **)0xffffffffc028a670)[0x1d] + 8) =
                     *(int64_t *)((*(int64_t **)0xffffffffc028a670)[0x1d] + 8) + 1;
                UNLOCK();
                iVar2 = -0xc;
            }
        } else {
            iVar5 = func_0xffffffff812cf470(0xffffffffc02ae650, 0xcc0);
            piVar4[3] = iVar5;
            piVar4 = *(int64_t **)0xffffffffc028a670;
            iVar5 = func_0xffffffff812cf470(0xffffffffc02ae65b, 0xcc0);
            piVar4[4] = iVar5;
            piVar4 = *(int64_t **)0xffffffffc028a670;
            if (((*(int64_t **)0xffffffffc028a670)[3] == 0) || ((*(int64_t **)0xffffffffc028a670)[4] == 0)) {
                iVar2 = -0xc;
                if ((2 < *(uint32_t *)0xffffffffc0277788) &&
                   ((*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0 && ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)
                    ))) {
                    iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279dc0, 0xffffffffc0295468);
                    goto joined_r0xffffffffc0259060;
                }
            } else {
                iVar5 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc0, 0xdc0, 0x10);
                piVar4[6] = iVar5;
                if ((int64_t *)(*(int64_t **)0xffffffffc028a670)[6] == (int64_t *)0x0) {
                    iVar2 = -0xc;
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0))
                       && ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                        iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279d80, 0xffffffffc0295468);
joined_r0xffffffffc0259129:
                        if (iVar2 != 0) {
code_r0xffffffffc025912f:
                            func_0xffffffff811545a0(0xffffffffc0299650, 0xffffffffc0295468);
                        }
                        goto code_r0xffffffffc0259062;
                    }
                } else {
                    *(int64_t *)(*(int64_t **)0xffffffffc028a670)[6] = *(int64_t *)0xffffffffc028a6a0;
                    piVar4 = *(int64_t **)0xffffffffc028a670;
                    iVar5 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc8, 0xdc0, 0x20);
                    piVar4[7] = iVar5;
                    if ((undefined8 *)(*(int64_t **)0xffffffffc028a670)[7] == (undefined8 *)0x0) {
                        iVar2 = -0xc;
                        if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                            (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
                           ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                            iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279d40, 0xffffffffc0295468);
                            goto joined_r0xffffffffc0259129;
                        }
                    } else {
                        *(undefined8 *)(*(int64_t **)0xffffffffc028a670)[7] = *(int64_t **)0xffffffffc028a698;
                        piVar4 = *(int64_t **)0xffffffffc028a670;
                        *(int64_t **)((*(int64_t **)0xffffffffc028a670)[7] + 8) = *(int64_t **)0xffffffffc028a690;
                        *(int64_t *)(piVar4[7] + 0x10) = *(int64_t *)0xffffffffc028a6a0;
                        iVar5 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc8, 0xdc0, 0x20);
                        piVar4[8] = iVar5;
                        if ((undefined8 *)(*(int64_t **)0xffffffffc028a670)[8] == (undefined8 *)0x0) {
                            iVar2 = -0xc;
                            if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
                               ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                                iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279d00, 0xffffffffc0295468);
                                if (iVar2 == 0) goto code_r0xffffffffc0259062;
                                goto code_r0xffffffffc025912f;
                            }
                        } else {
                            *(undefined8 *)(*(int64_t **)0xffffffffc028a670)[8] = *(int64_t **)0xffffffffc028a688;
                            piVar4 = *(int64_t **)0xffffffffc028a670;
                            piVar6 = *(int64_t **)0xffffffffc028a670 + 9;
                            *(int64_t **)((*(int64_t **)0xffffffffc028a670)[8] + 8) = *(int64_t **)0xffffffffc028a680;
                            *(int64_t *)(piVar4[8] + 0x10) = *(int64_t *)0xffffffffc028a6a0;
                            func_0xffffffff81147790(piVar6, 0xffffffffc02ae665, 0xffffffffc028a678);
                            piVar6 = *(int64_t **)0xffffffffc028a670;
                            piVar4 = *(int64_t **)0xffffffffc028a670 + 0xd;
                            (*(int64_t **)0xffffffffc028a670)[0xd] = (int64_t)piVar4;
                            piVar6[0xe] = (int64_t)piVar4;
                            iVar5 = func_0xffffffff812dbdb0(0xffffffffc02ae677, 0x3a0, 0, 0x4022000, 0xffffffffc021d1a0)
                            ;
                            piVar6[0x10] = iVar5;
                            piVar4 = *(int64_t **)0xffffffffc028a670;
                            if ((*(int64_t **)0xffffffffc028a670)[0x10] == 0) {
                                iVar2 = -0xc;
                                if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                    (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
                                   ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                                    iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279cc0, 0xffffffffc0295468);
                                    if (iVar2 != 0) {
                                        func_0xffffffff811545a0(0xffffffffc0299680, 0xffffffffc0295468);
                                    }
                                    goto code_r0xffffffffc0259062;
                                }
                            } else {
                                iVar5 = func_0xffffffff812dbdb0(0xffffffffc02ae683, 0x100, 0, 0, 0);
                                piVar4[0x11] = iVar5;
                                if ((*(int64_t **)0xffffffffc028a670)[0x11] == 0) {
                                    iVar2 = -0xc;
                                    if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                        (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
                                       ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                                        iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279c80, 0xffffffffc0295468);
                                        if (iVar2 != 0) {
                                            func_0xffffffff811545a0(0xffffffffc02996b8, 0xffffffffc0295468);
                                        }
                                        goto code_r0xffffffffc0259062;
                                    }
                                } else {
                                    iVar2 = sym.eout_030507_0xffffffffc0255710(*(int64_t **)0xffffffffc028a670);
                                    piVar4 = *(int64_t **)0xffffffffc028a670;
                                    uVar1 = *(undefined8 *)0xffffffff836085a8;
                                    if (iVar2 == 0) {
                                        piVar6 = *(int64_t **)0xffffffffc028a670 + 0x16;
                                        (*(int64_t **)0xffffffffc028a670)[0x16] = (int64_t)piVar6;
                                        piVar4[0x17] = (int64_t)piVar6;
                                        iVar5 = func_0xffffffff81cdd200(0xffffffffc02ae690, uVar1);
                                        piVar4[0xf] = iVar5;
                                        if ((*(int64_t **)0xffffffffc028a670)[0xf] == 0) {
                                            iVar2 = -0xc;
                                            if (((*(uint32_t *)0xffffffffc0277788 < 3) ||
                                                (*(int64_t **)0xffffffffc028a670 == (int64_t *)0x0)) ||
                                               ((*(int64_t **)0xffffffffc028a670)[0x1d] == 0))
                                            goto code_r0xffffffffc0258f37;
                                            iVar2 = func_0xffffffff81cf0ab0(0xffffffffc0279c00, 0xffffffffc0295468);
                                            if (iVar2 != 0) {
                                                func_0xffffffff811545a0
                                                          (0xffffffffc0299730, 0xffffffffc0295468, 0xffffffffc02ae690);
                                            }
                                            goto code_r0xffffffffc0259062;
                                        }
                                        iVar2 = func_0xffffffff814012b0
                                                          ((*(int64_t **)0xffffffffc028a670)[0xf], 0xffffffffc02ae698);
                                        piVar4 = *(int64_t **)0xffffffffc028a670;
                                        if (iVar2 == 0) {
                                            *(int64_t *)(*(int64_t *)0xffffffffc028a6a0 + 8) =
                                                 **(int64_t **)0xffffffffc028a670;
                                            **(int64_t **)0xffffffffc028a698 = piVar4[1];
                                            **(int64_t **)0xffffffffc028a690 = (*(int64_t **)0xffffffffc028a670)[2];
                                            **(int64_t **)0xffffffffc028a688 = (*(int64_t **)0xffffffffc028a670)[1];
                                            **(int64_t **)0xffffffffc028a680 = (*(int64_t **)0xffffffffc028a670)[2];
                                            **(int64_t **)0xffffffffc0282588 = (*(int64_t **)0xffffffffc028a670)[3];
                                            sym.vs_add_gv(1, *(int64_t **)0xffffffffc028a670);
                                            return 0;
                                        }
                                        if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                            (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
                                           ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                                            iVar3 = func_0xffffffff81cf0ab0(0xffffffffc0279bc0, 0xffffffffc0295468);
                                            if (iVar3 != 0) {
                                                func_0xffffffff811545a0
                                                          (0xffffffffc0299768, 0xffffffffc0295468, 0xffffffffc02ae690);
                                            }
                                            goto code_r0xffffffffc0258f07;
                                        }
                                    } else if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                               (*(int64_t **)0xffffffffc028a670 != (int64_t *)0x0)) &&
                                              ((*(int64_t **)0xffffffffc028a670)[0x1d] != 0)) {
                                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc0279c40, 0xffffffffc0295468);
                                        if (iVar3 != 0) {
                                            func_0xffffffff811545a0(0xffffffffc02996f0, 0xffffffffc0295468, iVar2);
                                        }
code_r0xffffffffc0258f07:
                                        LOCK();
                                        *(int64_t *)((*(int64_t **)0xffffffffc028a670)[0x1d] + 8) =
                                             *(int64_t *)((*(int64_t **)0xffffffffc028a670)[0x1d] + 8) + 1;
                                        UNLOCK();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(int64_t **)0xffffffffc028a670)[0xf] != 0) {
        func_0xffffffff81cdc840();
    }
code_r0xffffffffc0258f37:
    sym.fuse_req_layouts_destroy(*(int64_t **)0xffffffffc028a670);
    if ((*(int64_t **)0xffffffffc028a670)[0x11] != 0) {
        func_0xffffffff812db9f0();
    }
    if ((*(int64_t **)0xffffffffc028a670)[0x10] != 0) {
        func_0xffffffff812db9f0();
    }
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[8]);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[7]);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[6]);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[3]);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[4]);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[2]);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[1]);
    func_0xffffffff812dc810(**(int64_t **)0xffffffffc028a670);
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a670)[0x1d]);
    func_0xffffffff812dc810(*(int64_t **)0xffffffffc028a670);
    *(undefined8 *)0xffffffffc028a670 = (int64_t *)0x0;
    return iVar2;
}

/* === fuse_gvs_cleanup @ entry 0xffffffffc0259460 body 0xffffffffc0259466 size 0x118 (source key2.txt) === */
void fcn.ffffffffc0259466(void)
{
    sym.vs_clean_gv(1);
    func_0xffffffff81401220((*(undefined8 **)0xffffffffc028a670)[0xf], 0xffffffffc02ae698);
    func_0xffffffff81cdc840((*(undefined8 **)0xffffffffc028a670)[0xf]);
    sym.fuse_req_layouts_destroy(*(undefined8 **)0xffffffffc028a670);
    func_0xffffffff812db9f0((*(undefined8 **)0xffffffffc028a670)[0x11]);
    func_0xffffffff81178fe0();
    func_0xffffffff812db9f0((*(undefined8 **)0xffffffffc028a670)[0x10]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[8]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[7]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[6]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[3]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[4]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[2]);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[1]);
    func_0xffffffff812dc810(**(undefined8 **)0xffffffffc028a670);
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a670)[0x1d]);
    func_0xffffffff812dc810(*(undefined8 **)0xffffffffc028a670);
    *(undefined8 *)0xffffffffc028a670 = (undefined8 *)0x0;
    return;
}

/* === fuse_gvs_stage2 @ entry 0xffffffffc0259680 body 0xffffffffc0259686 size 0xe (source extra) === */

void fcn.ffffffffc0259686(void)
{
    *(undefined *)0xffffffffc028a678 = 0;
    return;
}

/* === fuse_conn_init @ entry 0xffffffffc0251680 body 0xffffffffc0251686 size 0x469 (source key2.txt) === */
void fcn.ffffffffc0251686(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4)
{
    uint32_t *puVar1;
    int64_t iVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t iVar5;
    uint32_t uVar6;
    uint32_t uVar7;
    int32_t iVar8;
    undefined4 uVar9;
    int64_t iVar10;
    uint64_t uVar11;
    undefined8 *puVar12;
    uint8_t uVar13;
    int64_t var_50h;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    uVar13 = 0;
    iVar10 = *(int64_t *)(arg1 + 0x4b0);
    iVar2 = *(int64_t *)(arg1 + 0x490);
    iVar3 = *(int64_t *)(arg1 + 0x498);
    iVar4 = *(int64_t *)(arg1 + 0x4b8);
    iVar5 = *(int64_t *)(arg1 + 0x178);
    *(undefined8 *)arg1 = 0;
    *(undefined8 *)(arg1 + 0x5f8) = 0;
    puVar12 = (undefined8 *)(arg1 + 8U & 0xfffffffffffffff8);
    uVar11 = (uint64_t)(((int32_t)arg1 - (int32_t)puVar12) + 0x600U >> 3);
    for (; uVar11 != 0; uVar11 = uVar11 - 1) {
        *puVar12 = 0;
        puVar12 = puVar12 + 1;
    }
    *(int64_t *)(arg1 + 0x178) = iVar5;
    if (iVar5 != 0) {
        iVar8 = 0;
        uVar7 = *(uint32_t *)0xffffffff82b73430;
        while (uVar6 = func_0xffffffff81712350(0xffffffff82b732a0, uVar7, (int64_t)iVar8),
              uVar7 = *(uint32_t *)0xffffffff82b73430, uVar6 < *(uint32_t *)0xffffffff82b73430) {
            iVar8 = uVar6 + 1;
            puVar12 = (undefined8 *)
                      (*(int64_t *)(arg1 + 0x178) + *(int64_t *)((int64_t)(int32_t)uVar6 * 8 + -0x7dcb2280));
            *puVar12 = 0;
            puVar12[0x234] = 0;
            uVar11 = (uint64_t)
                     (((int32_t)puVar12 - (int32_t)(undefined8 *)((uint64_t)(puVar12 + 1) & 0xfffffffffffffff8)) +
                      0x11a8U >> 3);
            puVar12 = (undefined8 *)((uint64_t)(puVar12 + 1) & 0xfffffffffffffff8);
            for (; uVar11 != 0; uVar11 = uVar11 - 1) {
                *puVar12 = 0;
                puVar12 = puVar12 + (uint64_t)uVar13 * -2 + 1;
            }
        }
    }
    *(int64_t *)(arg1 + 0x490) = iVar2;
    if (iVar2 != 0) {
        sym.fy(iVar2);
    }
    *(int64_t *)(arg1 + 0x498) = iVar3;
    if (iVar3 != 0) {
        sym.fy(iVar3);
    }
    iVar8 = 0;
    *(int64_t *)(arg1 + 0x4b0) = iVar10;
    if (iVar10 != 0) {
        while (uVar7 = func_0xffffffff81712350(0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, (int64_t)iVar8),
              uVar7 < *(uint32_t *)0xffffffff82b73430) {
            iVar8 = uVar7 + 1;
            *(undefined4 *)(*(int64_t *)(arg1 + 0x4b0) + *(int64_t *)((int64_t)(int32_t)uVar7 * 8 + -0x7dcb2280)) = 0;
        }
    }
    *(int64_t *)(arg1 + 0x4b8) = iVar4;
    if (iVar4 != 0) {
        iVar8 = 0;
        uVar7 = *(uint32_t *)0xffffffff82b73430;
        while (uVar6 = func_0xffffffff81712350(0xffffffff82b732a0, uVar7, (int64_t)iVar8),
              uVar7 = *(uint32_t *)0xffffffff82b73430, uVar6 < *(uint32_t *)0xffffffff82b73430) {
            iVar8 = uVar6 + 1;
            puVar12 = (undefined8 *)
                      (*(int64_t *)(arg1 + 0x4b8) + *(int64_t *)((int64_t)(int32_t)uVar6 * 8 + -0x7dcb2280));
            *puVar12 = 0;
            puVar12[1] = 0;
        }
    }
    iVar10 = 0;
    do {
        *(undefined8 *)(arg1 + 0x180 + iVar10 * 2) = 10;
        *(undefined8 *)(arg1 + 0x188 + iVar10 * 2) = 10;
        *(undefined8 *)(arg1 + 0x310 + iVar10) = 0x200000002;
        iVar10 = iVar10 + 8;
    } while (iVar10 != 200);
    *(undefined4 *)arg1 = 0;
    *(undefined4 *)(arg1 + 0x138) = 0;
    func_0xffffffff81147ef0(arg1 + 0x430, 0xffffffffc02ae2c0, 0xffffffffc0282660);
    *(undefined4 *)(arg1 + 4) = 1;
    *(undefined4 *)(arg1 + 8) = 1;
    func_0xffffffff81137b90(arg1 + 0x148, 0xffffffffc02ae2cc, 0xffffffffc0282660);
    *(undefined8 *)(arg1 + 0x48) = 0;
    puVar12 = (undefined8 *)(arg1 + 0x50U & 0xfffffffffffffff8);
    *(undefined8 *)(arg1 + 0x100) = 0;
    uVar11 = (uint64_t)(((int32_t)arg1 - (int32_t)puVar12) + 0x108U >> 3);
    for (; uVar11 != 0; uVar11 = uVar11 - 1) {
        *puVar12 = 0;
        puVar12 = puVar12 + (uint64_t)uVar13 * -2 + 1;
    }
    func_0xffffffff81137b90(arg1 + 0x50, 0xffffffffc02ae2df, 0xffffffffc0282660);
    *(undefined4 *)(arg1 + 0x48) = 1;
    *(int64_t *)(arg1 + 0x70) = arg1 + 0x70;
    *(int64_t *)(arg1 + 0x78) = arg1 + 0x70;
    *(int64_t *)(arg1 + 0x80) = arg1 + 0x80;
    *(int64_t *)(arg1 + 0x88) = arg1 + 0x80;
    *(int64_t *)(arg1 + 0xa8) = arg1 + 0x90;
    *(undefined8 *)(arg1 + 0x110) = 0;
    *(int64_t *)(arg1 + 0xc0) = arg3;
    *(undefined8 *)(arg1 + 0x13c) = 0;
    *(int64_t *)(arg1 + 200) = arg4;
    *(int64_t *)(arg1 + 0x128) = arg1 + 0x128;
    *(int64_t *)(arg1 + 0x130) = arg1 + 0x128;
    *(int64_t *)(arg1 + 0x3e0) = arg1 + 0x3e0;
    *(int64_t *)(arg1 + 1000) = arg1 + 0x3e0;
    *(int64_t *)(arg1 + 0x458) = arg1 + 0x458;
    *(int64_t *)(arg1 + 0x460) = arg1 + 0x458;
    *(undefined4 *)(arg1 + 0x170) = 0;
    *(undefined8 *)(arg1 + 0x118) = 0x90000000c;
    *(undefined8 *)(arg1 + 0x108) = 0;
    *(undefined4 *)(arg1 + 0x160) = 1;
    *(undefined8 *)(arg1 + 0x418) = 1;
    func_0xffffffff8182b100(arg1 + 0x408, 0x10);
    *(undefined8 *)(arg1 + 0x28) = 0xffffffff82ba7e20;
    if (arg2 != 0) {
        LOCK();
        puVar1 = (uint32_t *)(arg2 + 0x104);
        uVar7 = *puVar1;
        *puVar1 = *puVar1 + 1;
        UNLOCK();
        if (uVar7 == 0) {
            func_0xffffffff817159d0(arg2 + 0x104, 2);
        } else if ((int32_t)(uVar7 + 1 | uVar7) < 0) {
            func_0xffffffff817159d0(arg2 + 0x104, 1);
        }
    }
    *(uint8_t *)(arg1 + 0x165) = *(uint8_t *)(arg1 + 0x165) & 0x7f;
    *(uint16_t *)(arg1 + 0x16a) = *(uint16_t *)(arg1 + 0x16a) & 0xf7bf;
    *(int64_t *)(arg1 + 0x30) = arg2;
    *(undefined8 *)(arg1 + 0x40) = 0x100000020;
    uVar9 = sym.get_vsm_version();
    *(undefined8 *)(arg1 + 0x4c0) = 0;
    *(undefined4 *)(arg1 + 0x468) = uVar9;
    *(int64_t *)(arg1 + 0x3f8) = arg1 + 0x3f8;
    *(int64_t *)(arg1 + 0x400) = arg1 + 0x3f8;
    *(undefined8 *)(arg1 + 0x470) = 1;
    *(undefined4 *)(arg1 + 0x4a0) = 0;
    *(undefined8 *)(arg1 + 0x4a8) = 0;
    return;
}

// WARNING: [rz-ghidra] Removing arg arg_36h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_34h because it doesn't fit into ProtoModel

/* === fuse_backend_init @ entry 0xffffffffc024f980 body 0xffffffffc024f986 size 0x1a5 (source key2.txt) === */
undefined8 fcn.ffffffffc024f986(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4)
{
    int32_t iVar1;
    int64_t iVar2;
    int64_t *piVar3;
    undefined8 uVar4;
    int64_t *piVar5;
    uint32_t uVar6;
    uint64_t uVar7;
    
    func_0xffffffff811545a0(0xffffffffc0298a48, arg1, arg2);
    *(int64_t *)(arg1 + 0x10) = arg2;
    *(int64_t *)(arg1 + 0x18) = arg3;
    func_0xffffffff81147ef0(arg1 + 0x20, 0xffffffffc02ae2a0, 0xffffffffc0282658);
    *(uint8_t *)(arg1 + 0x5c) = *(uint8_t *)(arg1 + 0x5c) | 1;
    *(int64_t *)(arg1 + 0x48) = arg1 + 0x48;
    *(int64_t *)(arg1 + 0x50) = arg1 + 0x48;
    *(int64_t *)(arg1 + 0x60) = arg4;
    *(undefined4 *)(arg1 + 0x58) = 0;
    uVar4 = *(undefined8 *)0xffffffff8234fc08;
    *(undefined4 *)(arg1 + 0x70) = 2;
    iVar2 = func_0xffffffff812dbff0(uVar4, 0xdc0, 0x2000);
    *(int64_t *)(arg1 + 0x68) = iVar2;
    if (iVar2 == 0) {
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar1 = func_0xffffffff81cf0ab0(0xffffffffc02788e0, 0xffffffffc02950a0);
            if (iVar1 != 0) {
                func_0xffffffff811545a0(0xffffffffc0298a88, 0xffffffffc02950a0);
            }
            LOCK();
            piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar3 = *piVar3 + 1;
            UNLOCK();
        }
        uVar4 = 0xfffffff4;
    } else {
        uVar7 = 0;
        if (*(int32_t *)(arg1 + 0x70) != 0) {
            while( true ) {
                piVar5 = (int64_t *)(iVar2 + uVar7 * 0x1000);
                *piVar5 = arg1;
                piVar3 = piVar5 + 2;
                *(undefined4 *)(piVar5 + 1) = 0;
                do {
                    *piVar3 = (int64_t)piVar3;
                    piVar3[1] = (int64_t)piVar3;
                    piVar3 = piVar3 + 3;
                } while (piVar5 + 0x182 != piVar3);
                uVar6 = (int32_t)uVar7 + 1;
                uVar7 = (uint64_t)uVar6;
                func_0xffffffff81137b90(piVar5 + 0x182, 0xffffffffc02ae28f, 0xffffffffc0282658);
                *(uint8_t *)(piVar5 + 0x186) = *(uint8_t *)(piVar5 + 0x186) & 0xfe;
                *(undefined4 *)(piVar5 + 0x188) = 0;
                piVar5[0x185] = 0xc00000000;
                *(undefined4 *)((int64_t)piVar5 + 0xc3c) = 0;
                *(undefined4 *)((int64_t)piVar5 + 0xc44) = 0;
                if (*(uint32_t *)(arg1 + 0x70) <= uVar6) break;
                iVar2 = *(int64_t *)(arg1 + 0x68);
            }
        }
        uVar4 = 0;
    }
    return uVar4;
}

// WARNING: [rz-ghidra] Detected overlap for variable var_10ch
// WARNING: [rz-ghidra] Detected overlap for variable var_12ch
// WARNING: [rz-ghidra] Detected overlap for variable var_fch
// WARNING: [rz-ghidra] Detected overlap for variable var_c4h
// WARNING: [rz-ghidra] Detected overlap for variable var_f8h
// WARNING: [rz-ghidra] Detected overlap for variable var_c0h
// WARNING: [rz-ghidra] Detected overlap for variable var_c2h
// WARNING: [rz-ghidra] Detected overlap for variable var_128h
// WARNING: [rz-ghidra] Detected overlap for variable var_124h
// WARNING: [rz-ghidra] Detected overlap for variable var_120h
// WARNING: [rz-ghidra] Detected overlap for variable var_11ch

/* === fuse_do_ioctl @ entry 0xffffffffc024e360 body 0xffffffffc024e366 size 0xd05 (source key2.txt) === */
int64_t fcn.ffffffffc024e366(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4, int64_t arg_48h)
{
    int32_t *piVar1;
    undefined8 *puVar2;
    int64_t *piVar3;
    int64_t iVar4;
    code *pcVar5;
    undefined4 uVar6;
    int32_t iVar7;
    uint32_t uVar8;
    int32_t iVar9;
    uint64_t *puVar10;
    undefined8 uVar11;
    int64_t iVar12;
    uint32_t uVar13;
    int64_t iVar14;
    uint64_t uVar15;
    uint64_t uVar16;
    uint64_t *puVar17;
    uint32_t uVar18;
    uint32_t uVar19;
    uint64_t *puVar20;
    uint64_t *puVar21;
    uint32_t uVar22;
    int64_t *piVar23;
    uint64_t *puVar24;
    uint64_t uVar25;
    uint64_t uVar26;
    uint64_t uVar27;
    int64_t in_GS_OFFSET;
    int64_t var_168h;
    int64_t var_160h;
    int64_t var_158h;
    int64_t var_150h;
    int64_t var_148h;
    int64_t var_140h;
    int64_t var_138h;
    int64_t var_130h;
    int32_t var_128h;
    uint8_t var_124h;
    uint32_t var_120h;
    uint32_t var_11ch;
    int64_t var_118h;
    int64_t var_110h;
    int64_t var_108h;
    int64_t var_100h;
    undefined var_f8h [24];
    int64_t var_e0h;
    int64_t var_d0h;
    int64_t var_c8h;
    int64_t var_b8h;
    int64_t var_b0h;
    int64_t var_a8h;
    int64_t var_88h;
    int64_t var_80h;
    int64_t var_78h;
    int64_t var_50h;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    piVar3 = *(int64_t **)(arg1 + 200);
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    iVar12 = *piVar3;
    var_100h = 0;
    var_118h = piVar3[3];
    piVar23 = &var_d0h;
    for (iVar14 = 0x13; iVar14 != 0; iVar14 = iVar14 + -1) {
        *piVar23 = 0;
        piVar23 = piVar23 + 1;
    }
    uVar18 = (uint32_t)arg2;
    uVar19 = *(uint32_t *)(iVar12 + 0x40);
    uVar8 = (uint32_t)arg4 | 8;
    if ((arg4 & 1U) == 0) {
        uVar8 = (uint32_t)arg4;
    }
    var_110h = CONCAT44(uVar18, uVar8);
    var_108h = arg3;
    var_50h = func_0xffffffff812dc640((uint64_t)uVar19 << 4, 0xdc0);
    var_48h = var_50h + (uint64_t)uVar19 * 8;
    puVar10 = (uint64_t *)func_0xffffffff8130f770(0xcc0, 0);
    if ((var_50h != 0) && (puVar10 != (uint64_t *)0x0)) {
        iVar9 = *(int32_t *)(iVar12 + 0x40);
        iVar7 = 0;
        if (iVar9 != 0) {
            do {
                iVar14 = (int64_t)iVar7;
                iVar7 = iVar7 + 1;
                piVar1 = (int32_t *)(var_48h + iVar14 * 8);
                *piVar1 = 0x1000 - piVar1[1];
            } while (iVar7 != iVar9);
        }
        var_148h = (int64_t)puVar10;
        if ((arg4 & 2U) == 0) {
            *puVar10 = arg3;
            if (uVar18 == 0x40086602) {
                uVar27 = 0;
                uVar19 = 1;
                puVar10[1] = 4;
                puVar20 = (uint64_t *)0x0;
            } else if (uVar18 == 0x80086601) {
                uVar19 = 0;
                uVar27 = 1;
                puVar10[1] = 4;
                var_148h = (int64_t)(uint64_t *)0x0;
                puVar20 = puVar10;
            } else {
                puVar10[1] = (uint64_t)((uint32_t)((uint64_t)arg2 >> 0x10) & 0x3fff);
                uVar19 = uVar18 & 0x40000000;
                if ((arg2 & 0x40000000U) == 0) {
                    var_148h = 0;
                } else {
                    uVar19 = 1;
                }
                uVar27 = (uint64_t)arg2 >> 0x1f & 1;
                puVar20 = (uint64_t *)0x0;
                if ((int32_t)uVar18 < 0) {
                    puVar20 = puVar10;
                }
            }
        } else {
            uVar27 = 0;
            uVar19 = 0;
            var_148h = (int64_t)(uint64_t *)0x0;
            puVar20 = (uint64_t *)0x0;
        }
        uVar16 = (uint64_t)uVar19;
        uVar8 = *(uint32_t *)(iVar12 + 0x40);
        var_140h = (uint64_t)uVar19;
        if (uVar19 == 0) goto code_r0xffffffffc024ea95;
code_r0xffffffffc024e4d2:
        uVar25 = 0;
        puVar17 = (uint64_t *)var_148h;
        do {
            uVar25 = uVar25 + puVar17[1];
            puVar17 = puVar17 + 2;
        } while ((uint64_t *)(var_148h + var_140h * 2 * 8) != puVar17);
        uVar16 = uVar25 & 0xffffffff;
code_r0xffffffffc024e502:
        uVar15 = uVar27;
        var_100h = uVar16;
        if ((int32_t)uVar27 == 0) goto code_r0xffffffffc024eab3;
code_r0xffffffffc024e50e:
        uVar26 = 0;
        puVar17 = puVar20;
        do {
            uVar26 = uVar26 + puVar17[1];
            puVar17 = puVar17 + 2;
        } while (puVar20 + uVar27 * 2 != puVar17);
        uVar15 = uVar26 & 0xffffffff;
        if (uVar26 < 0x1000) {
            uVar26 = 0x1000;
        }
        do {
            uVar6 = (undefined4)var_100h;
            var_100h = CONCAT44((int32_t)uVar15, (undefined4)var_100h);
            uVar16 = uVar26;
            if (uVar26 <= uVar25) {
                uVar16 = uVar25;
            }
            uVar16 = uVar16 + 0xfff >> 0xc;
            uVar19 = (uint32_t)uVar16;
            if (uVar8 < uVar19) {
                if (((3 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar9 = func_0xffffffff81cf0ab0(0xffffffffc02785a0, 0xffffffffc0294fd8);
                    if (iVar9 != 0) {
                        func_0xffffffff811545a0
                                  (0xffffffffc02987a0, 0xffffffffc0294fd8, uVar16 & 0xffffffff, 
                                   *(undefined4 *)(iVar12 + 0x40));
                    }
                    LOCK();
                    **(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0xe8) =
                         **(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 1;
                    UNLOCK();
                }
                goto code_r0xffffffffc024e5cd;
            }
            for (; (uint32_t)var_40h < uVar19; var_40h._0_4_ = (uint32_t)var_40h + 1) {
                puVar2 = (undefined8 *)(var_50h + (uint64_t)(uint32_t)var_40h * 8);
                uVar11 = func_0xffffffff81332fd0(0xcc2, 0);
                *puVar2 = uVar11;
                if (*(int64_t *)(var_50h + (uint64_t)(uint32_t)var_40h * 8) == 0) {
                    if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc024e5cd;
                    iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0278560, 0xffffffffc0294fd8);
                    if (iVar9 != 0) {
                        func_0xffffffff811545a0(0xffffffffc02987f8, 0xffffffffc0294fd8);
                    }
                    goto code_r0xffffffffc024e966;
                }
            }
            var_c8h._0_4_ = 0x27;
            var_c8h._4_2_ = 1;
            var_b8h._0_4_ = 0x20;
            var_d0h = piVar3[4];
            var_b0h = (int64_t)&var_118h;
            if (uVar25 != 0) {
                var_c8h._4_2_ = 2;
                uVar19 = 0;
                stack0xffffffffffffff3e = unique0x100007ec | 0x80000;
                var_a8h._0_4_ = uVar6;
                func_0xffffffff8170cba0(var_f8h, 1, var_148h, var_140h, uVar25);
                while (var_e0h != 0) {
                    if ((uint32_t)var_40h <= uVar19) {
                        if ((*(int64_t *)0xffffffffc028a670 != 0) &&
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                            LOCK();
                            piVar23 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 0x10);
                            *piVar23 = *piVar23 + 1;
                            UNLOCK();
                        }
                        iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0278520, 0xffffffffc0294fd8);
                        if (iVar9 != 0) {
    // WARNING: Does not return
                            pcVar5 = (code *)invalidInstructionException();
                            (*pcVar5)();
                        }
                        break;
                    }
                    iVar14 = func_0xffffffff81710130
                                       (*(undefined8 *)(var_50h + (int64_t)(int32_t)uVar19 * 8), 0, 0x1000, var_f8h);
                    if (iVar14 != 0x1000) {
                        if (var_e0h != 0) goto code_r0xffffffffc024ebe3;
                        break;
                    }
                    uVar19 = uVar19 + 1;
                }
            }
            var_78h._0_4_ = (undefined4)uVar26;
            var_88h._0_4_ = 0x10;
            *(uint32_t *)0x0 = stack0xffffffffffffff3e & 0xffaf0000 | 0x500002;
            var_80h = (int64_t)&var_128h;
            uVar16 = sym.fuse_simple_request(iVar12, &var_d0h);
            uVar18 = var_11ch;
            uVar19 = var_120h;
            if (uVar16 == 0xffffffffffffffda) {
                iVar9 = -0x19;
                goto code_r0xffffffffc024e5d2;
            }
            if ((int64_t)uVar16 < 0) {
                iVar9 = (int32_t)uVar16;
                if ((((iVar9 != -0x19) && (2 < *(uint32_t *)0xffffffffc0277788)) &&
                    (*(int64_t *)0xffffffffc028a670 != 0)) && (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)
                   ) {
                    iVar7 = func_0xffffffff81cf0ab0(0xffffffffc02784e0, 0xffffffffc0294fd8);
                    if (iVar7 != 0) {
                        func_0xffffffff811545a0(0xffffffffc0298830, 0xffffffffc0294fd8, uVar16 & 0xffffffff);
                    }
                    LOCK();
                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                    *piVar3 = *piVar3 + 1;
                    UNLOCK();
                }
                goto code_r0xffffffffc024e5d2;
            }
            if (var_128h == -0x26) {
                var_128h = -0x19;
            }
            if ((var_124h & 4) == 0) {
                if ((int64_t)uVar16 <= (int64_t)((uint64_t)var_100h >> 0x20)) {
                    uVar19 = 0;
                    func_0xffffffff8170cba0(var_f8h, 0, puVar20, uVar27, uVar16);
                    if (var_e0h != 0) goto code_r0xffffffffc024ef21;
                    goto code_r0xffffffffc024ef5f;
                }
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar9 = func_0xffffffff81cf0ab0(0xffffffffc02783a0, 0xffffffffc0294fd8);
                    if (iVar9 != 0) {
                        func_0xffffffff811545a0(0xffffffffc0298970, 0xffffffffc0294fd8, uVar16, var_100h._4_4_);
                    }
                    goto code_r0xffffffffc024ee5e;
                }
code_r0xffffffffc024eb44:
                iVar9 = -5;
                goto code_r0xffffffffc024e5d2;
            }
            if ((arg4 & 2U) == 0) {
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar9 = func_0xffffffff81cf0ab0(0xffffffffc02784a0, 0xffffffffc0294fd8);
                    if (iVar9 != 0) {
                        func_0xffffffff811545a0(0xffffffffc0298870, 0xffffffffc0294fd8);
                    }
code_r0xffffffffc024ee5e:
                    LOCK();
                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                    *piVar3 = *piVar3 + 1;
                    UNLOCK();
                }
                goto code_r0xffffffffc024eb44;
            }
            uVar27 = (uint64_t)var_120h;
            if (((0x100 < var_120h) || (0x100 < var_11ch)) || (uVar8 = var_120h + var_11ch, 0x100 < uVar8)) {
                if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc024e5cd;
                iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0278460, 0xffffffffc0294fd8);
                if (iVar9 != 0) {
                    func_0xffffffff811545a0(0xffffffffc02988b0, 0xffffffffc0294fd8, var_120h, var_11ch);
                }
                goto code_r0xffffffffc024e966;
            }
            iVar14 = *(int64_t *)var_50h;
            iVar4 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
            *(int32_t *)(iVar4 + 0xafc) = *(int32_t *)(iVar4 + 0xafc) + 1;
            uVar25 = (uint64_t)uVar8;
            puVar20 = (uint64_t *)
                      ((iVar14 - *(int64_t *)0xffffffff8234c5b8 >> 6) * 0x1000 + *(int64_t *)0xffffffff8234c5c8);
            if (*(uint32_t *)(iVar12 + 0x3d8) < 0x10) {
                if (uVar16 == uVar25 * 8) {
                    if ((arg4 & 1U) == 0) {
                        *(int32_t *)(iVar4 + 0xafc) = *(int32_t *)(iVar4 + 0xafc) + -1;
                        iVar9 = -0x16;
                        goto code_r0xffffffffc024e5d2;
                    }
                    puVar17 = puVar20;
                    puVar24 = puVar10;
                    if (uVar8 == 0) goto code_r0xffffffffc024edc2;
                    do {
                        puVar21 = puVar17 + 1;
                        *puVar24 = (uint64_t)(uint32_t)*puVar17;
                        puVar24[1] = (uint64_t)*(uint32_t *)((int64_t)puVar17 + 4);
                        puVar17 = puVar21;
                        puVar24 = puVar24 + 2;
                    } while ((uint64_t *)(uVar16 + (int64_t)puVar20) != puVar21);
code_r0xffffffffc024e859:
                    piVar1 = (int32_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0xafc);
                    *piVar1 = *piVar1 + -1;
                } else {
                    if (uVar16 != uVar25 << 4) goto code_r0xffffffffc024eed2;
                    func_0xffffffff81d05fe0(puVar10);
                    *(int32_t *)(iVar4 + 0xafc) = *(int32_t *)(iVar4 + 0xafc) + -1;
                }
                puVar20 = puVar10 + (uint64_t)uVar19 * 2;
                uVar8 = *(uint32_t *)(iVar12 + 0x40);
                uVar22 = uVar8 << 0xc;
                if ((uint64_t)uVar19 != 0) goto code_r0xffffffffc024e891;
                if (uVar18 == 0) {
code_r0xffffffffc024efd1:
                    uVar16 = 0;
                    uVar25 = 0;
                    var_140h = 0;
                    uVar27 = 0;
                    var_148h = (int64_t)puVar10;
                    goto code_r0xffffffffc024e502;
                }
                uVar27 = 0;
code_r0xffffffffc024e9fd:
                uVar25 = 0;
                do {
                    iVar14 = uVar25 * 2;
                    if ((uint64_t)uVar22 < puVar20[iVar14 + 1]) {
                        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc024e5cd;
                        iVar9 = func_0xffffffff81cf0ab0(0xffffffffc02783e0, 0xffffffffc0294fd8);
                        if (iVar9 != 0) {
                            func_0xffffffff811545a0(0xffffffffc0298930, 0xffffffffc0294fd8, 0xfffffff4);
                        }
                        goto code_r0xffffffffc024e966;
                    }
                    uVar25 = uVar25 + 1;
                    uVar22 = uVar22 - (int32_t)puVar20[iVar14 + 1];
                    uVar16 = uVar27;
                } while (uVar18 != uVar25);
            } else {
                if (uVar16 != uVar25 << 4) {
code_r0xffffffffc024eed2:
                    *(int32_t *)(iVar4 + 0xafc) = *(int32_t *)(iVar4 + 0xafc) + -1;
                    goto code_r0xffffffffc024eb44;
                }
                puVar17 = (uint64_t *)(uVar16 + (int64_t)puVar20);
                iVar14 = (int64_t)puVar10 - (int64_t)puVar20;
                if (uVar8 != 0) {
                    do {
                        uVar16 = *puVar20;
                        puVar24 = (uint64_t *)(iVar14 + (int64_t)puVar20);
                        *puVar24 = uVar16;
                        uVar25 = puVar20[1];
                        puVar24[1] = uVar25;
                        if (((arg4 & 1U) != 0) && (((uVar16 & 0xffffffff) != *puVar20 || (0xffffffff < uVar25)))) {
                            piVar1 = (int32_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0xafc);
                            *piVar1 = *piVar1 + -1;
                            goto code_r0xffffffffc024eb44;
                        }
                        puVar20 = puVar20 + 2;
                    } while (puVar17 != puVar20);
                    goto code_r0xffffffffc024e859;
                }
code_r0xffffffffc024edc2:
                *(int32_t *)(iVar4 + 0xafc) = *(int32_t *)(iVar4 + 0xafc) + -1;
                puVar20 = puVar10 + (uint64_t)var_120h * 2;
                uVar8 = *(uint32_t *)(iVar12 + 0x40);
                if ((uint64_t)var_120h == 0) goto code_r0xffffffffc024efd1;
                uVar22 = uVar8 << 0xc;
code_r0xffffffffc024e891:
                uVar16 = 0;
                puVar17 = puVar10;
                uVar13 = uVar22;
                do {
                    if ((uint64_t)uVar13 < puVar17[1]) {
                        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc024e5cd;
                        iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0278420, 0xffffffffc0294fd8);
                        if (iVar9 != 0) {
                            func_0xffffffff811545a0(0xffffffffc02988f0, 0xffffffffc0294fd8, 0xfffffff4);
                        }
                        goto code_r0xffffffffc024e966;
                    }
                    uVar16 = uVar16 + 1;
                    uVar13 = uVar13 - (int32_t)puVar17[1];
                    puVar17 = puVar17 + 2;
                } while (uVar16 != uVar19);
                uVar16 = (uint64_t)uVar19;
                if (uVar18 != 0) goto code_r0xffffffffc024e9fd;
            }
            uVar27 = (uint64_t)uVar18;
            var_148h = (int64_t)puVar10;
            var_140h = uVar16;
            if ((int32_t)uVar16 != 0) goto code_r0xffffffffc024e4d2;
code_r0xffffffffc024ea95:
            uVar25 = 0;
            var_140h = 0;
            uVar15 = uVar27;
            var_100h = uVar16;
            if ((int32_t)uVar27 != 0) goto code_r0xffffffffc024e50e;
code_r0xffffffffc024eab3:
            uVar26 = 0x1000;
            uVar27 = uVar15;
            var_100h = uVar16;
        } while( true );
    }
    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
        iVar9 = func_0xffffffff81cf0ab0(0xffffffffc02785e0, 0xffffffffc0294fd8);
        if (iVar9 != 0) {
            func_0xffffffff811545a0(0xffffffffc0298770, 0xffffffffc0294fd8);
        }
code_r0xffffffffc024e966:
        LOCK();
        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
        *piVar3 = *piVar3 + 1;
        UNLOCK();
    }
code_r0xffffffffc024e5cd:
    iVar9 = -0xc;
    goto code_r0xffffffffc024e5d2;
code_r0xffffffffc024ef74:
    iVar9 = 0;
    goto code_r0xffffffffc024e5d2;
code_r0xffffffffc024ef21:
    if (uVar19 < (uint32_t)var_40h) {
        iVar12 = func_0xffffffff8170f060(*(undefined8 *)(var_50h + (int64_t)(int32_t)uVar19 * 8), 0, 0x1000, var_f8h);
        if (iVar12 == 0x1000) {
            uVar19 = uVar19 + 1;
            if (var_e0h == 0) goto code_r0xffffffffc024ef74;
            goto code_r0xffffffffc024ef21;
        }
        if (var_e0h == 0) goto code_r0xffffffffc024ef5f;
code_r0xffffffffc024ebe3:
        iVar9 = -0xe;
    } else {
        if ((*(int64_t *)0xffffffffc028a670 != 0) && (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            LOCK();
            piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 0x10);
            *piVar3 = *piVar3 + 1;
            UNLOCK();
        }
        iVar9 = func_0xffffffff81cf0ab0(0xffffffffc0278360, 0xffffffffc0294fd8);
        if (iVar9 != 0) {
    // WARNING: Does not return
            pcVar5 = (code *)invalidInstructionException();
            (*pcVar5)();
        }
code_r0xffffffffc024ef5f:
        iVar9 = 0;
    }
code_r0xffffffffc024e5d2:
    func_0xffffffff813132f0(puVar10, 0);
    while ((uint32_t)var_40h != 0) {
        var_40h._0_4_ = (uint32_t)var_40h - 1;
        func_0xffffffff81313230(*(undefined8 *)(var_50h + (uint64_t)(uint32_t)var_40h * 8), 0);
    }
    func_0xffffffff812dc810(var_50h);
    if (iVar9 == 0) {
        iVar9 = var_128h;
    }
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return (int64_t)iVar9;
    }
    // WARNING: Does not return
    pcVar5 = (code *)invalidInstructionException();
    (*pcVar5)();
}

/* === fuse_file_read_iter @ entry 0xffffffffc024d610 body 0xffffffffc024d616 size 0x1a2 (source key_iface.txt) === */
int64_t fcn.ffffffffc024d616(int64_t arg1, int64_t arg2)
{
    int64_t iVar1;
    undefined8 uVar2;
    undefined8 uVar3;
    code *pcVar4;
    int32_t iVar5;
    int64_t iVar6;
    int64_t iVar7;
    int64_t iVar8;
    int64_t *piVar9;
    int64_t in_GS_OFFSET;
    uint8_t uVar10;
    int64_t var_88h;
    undefined4 var_80h;
    undefined var_7ch [4];
    int64_t var_78h;
    int64_t var_50h;
    int64_t var_40h;
    int64_t var_38h;
    
    uVar10 = 0;
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    iVar8 = *(int64_t *)arg1;
    iVar7 = *(int64_t *)(iVar8 + 200);
    iVar1 = *(int64_t *)(*(int64_t *)(**(int64_t **)(iVar8 + 0xd8) + 0x38) + 0x360);
    if ((*(uint64_t *)(*(int64_t *)(iVar8 + 0xa8) + 0x2e8) & 8) != 0) {
        iVar8 = -5;
        goto code_r0xffffffffc024d716;
    }
    uVar2 = *(undefined8 *)(arg2 + 0x18);
    iVar6 = func_0xffffffff81192470();
    if ((*(uint8_t *)(iVar7 + 0x2c) & 1) == 0) {
        if ((*(char *)(*(int64_t *)(*(int64_t *)(**(int64_t **)(*(int64_t *)arg1 + 0xd8) + 0x38) + 0x360) + 0x168) <
             '\0') ||
           (*(uint64_t *)(**(int64_t **)(*(int64_t *)arg1 + 0xd8) + 0x60) <
            (uint64_t)(*(int64_t *)(arg2 + 0x18) + *(int64_t *)(arg1 + 8)))) {
            iVar5 = sym.phase_change_0xffffffffc0245df0();
            if (iVar5 != 0) {
                iVar8 = (int64_t)iVar5;
                goto code_r0xffffffffc024d6ee;
            }
        }
        iVar8 = func_0xffffffff812b19f0(arg1, arg2);
    } else if ((*(int64_t *)(arg1 + 0x10) == 0) || ((*(uint8_t *)(arg1 + 0x22) & 2) == 0)) {
        _var_7ch = 0;
        var_40h = 0;
        piVar9 = &var_78h;
        for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
            *piVar9 = 0;
            piVar9 = piVar9 + (uint64_t)uVar10 * -2 + 1;
        }
        var_80h = 1;
        uVar3 = *(undefined8 *)(*(int64_t *)arg1 + 0xa8);
        var_50h = arg1;
        iVar8 = sym.fuse_direct_io(&var_80h, arg2, arg1 + 8);
        sym.fuse_invalidate_atime(uVar3);
    } else {
        iVar8 = sym.fuse_direct_IO(arg1, arg2);
    }
code_r0xffffffffc024d6ee:
    if (-1 < iVar8) {
        *(undefined *)(iVar7 + 0x4c) = 1;
        iVar7 = func_0xffffffff81192470();
        sym.dule_0xffffffffc02523b0(*(undefined8 *)(iVar1 + 0x490), uVar2, iVar8, iVar7 - iVar6);
    }
code_r0xffffffffc024d716:
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return iVar8;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

// WARNING: [rz-ghidra] Variable var_1h extends beyond the stackframe. Try changing its type to something smaller.
// WARNING: [rz-ghidra] Detected overlap for variable var_7ch
// WARNING: [rz-ghidra] Detected overlap for variable var_80h

/* === fuse_file_write_iter @ entry 0xffffffffc024cfa0 body 0xffffffffc024cfa6 size 0x66c (source key_iface.txt) === */
int64_t fcn.ffffffffc024cfa6(int64_t arg1, int64_t arg2, int64_t arg_18h)
{
    int64_t *piVar1;
    uint8_t uVar2;
    uint32_t uVar3;
    int64_t iVar4;
    undefined8 uVar5;
    int64_t iVar6;
    int64_t *piVar7;
    int64_t *piVar8;
    code *pcVar9;
    char cVar10;
    int32_t iVar11;
    uint32_t uVar12;
    int64_t iVar13;
    int64_t iVar14;
    int64_t iVar15;
    int64_t iVar16;
    int64_t iVar17;
    uint64_t *puVar18;
    uint64_t uVar19;
    int64_t iVar20;
    int64_t in_GS_OFFSET;
    uint8_t uVar21;
    int64_t var_c0h;
    int64_t var_b8h;
    int64_t var_b0h;
    int64_t var_a8h;
    int64_t var_a0h;
    int64_t var_98h;
    int64_t var_90h;
    int64_t var_88h;
    undefined4 var_80h;
    undefined var_7ch [4];
    int64_t var_78h;
    int64_t var_50h;
    int64_t var_40h;
    int64_t var_38h;
    
    uVar21 = 0;
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    iVar4 = *(int64_t *)arg1;
    iVar17 = *(int64_t *)(iVar4 + 200);
    uVar19 = *(uint64_t *)(*(int64_t *)(iVar4 + 0xa8) + 0x2e8) >> 3;
    iVar4 = *(int64_t *)(*(int64_t *)(**(int64_t **)(iVar4 + 0xd8) + 0x38) + 0x360);
    if ((uVar19 & 1) != 0) {
        var_a0h = -5;
        goto code_r0xffffffffc024d2ef;
    }
    uVar5 = *(undefined8 *)(arg2 + 0x18);
    iVar13 = func_0xffffffff81192470();
    if ((*(uint8_t *)(iVar17 + 0x2c) & 1) == 0) {
        iVar6 = *(int64_t *)arg1;
        piVar7 = *(int64_t **)(iVar6 + 0xd8);
        piVar8 = *(int64_t **)(iVar6 + 200);
        iVar20 = *(int64_t *)(iVar6 + 0xa8);
        iVar17 = *piVar7;
        uVar19 = *(uint64_t *)(arg2 + 0x18);
        iVar14 = *piVar8;
        cVar10 = sym.fuse_inode_writeback(iVar20);
        if (cVar10 != '\0') {
code_r0xffffffffc024d2be:
            if ((*(uint8_t *)(piVar8 + 0x15) & 2) == 0) {
                sym.fuse_link_write_file.isra.0(*(undefined8 *)(iVar6 + 0xa8), *(undefined8 *)(iVar6 + 200));
                do {
                    uVar2 = *(uint8_t *)(piVar8 + 0x15);
                    LOCK();
                    uVar21 = *(uint8_t *)(piVar8 + 0x15);
                    if (uVar2 == uVar21) {
                        *(uint8_t *)(piVar8 + 0x15) = uVar2 | 2;
                        uVar21 = uVar2;
                    }
                    UNLOCK();
                } while (uVar2 != uVar21);
            }
            iVar11 = sym.phase_change_0xffffffffc0245df0(*piVar7, iVar6);
            iVar20 = (int64_t)iVar11;
            if ((int64_t)iVar11 == 0) {
                iVar20 = func_0xffffffff812b25b0(arg1, arg2);
            }
            goto code_r0xffffffffc024d2e6;
        }
        if ((*(uint8_t *)(iVar14 + 0x16b) & 0x20) != 0) {
            iVar15 = iVar20 + 0x310;
            func_0xffffffff81d12960(iVar15);
            cVar10 = sym.fuse_inode_writeback(iVar20);
            if (cVar10 == '\0') {
                if (*(char *)((int64_t)piVar8 + 0x4c) == '\0') {
                    if (uVar19 < 0x1000) {
                        *(int32_t *)(piVar8 + 9) = (int32_t)piVar8[9] + 1;
                    }
                    if (*(uint32_t *)(piVar8 + 9) < (uint32_t)*(uint8_t *)(iVar14 + 0x16c)) {
                        func_0xffffffff81d12a00(iVar15);
                        goto code_r0xffffffffc024d153;
                    }
                }
                func_0xffffffff81d12a00(iVar15);
                iVar17 = iVar20 + 0xb0;
                func_0xffffffff81d0f850(iVar17);
                func_0xffffffff81d12960(iVar15);
                cVar10 = sym.fuse_inode_writeback(iVar20);
                if (cVar10 == '\0') {
                    piVar1 = piVar8 + 6;
                    if (piVar1 == (int64_t *)piVar8[6]) {
                        iVar14 = *(int64_t *)(iVar20 + 0x2a0);
                        cVar10 = func_0xffffffff81729e20();
                        if (cVar10 != '\0') {
                            *(int64_t **)(iVar14 + 8) = piVar1;
                            piVar8[6] = iVar14;
                            piVar8[7] = iVar20 + 0x2a0;
                            *(int64_t **)(iVar20 + 0x2a0) = piVar1;
                        }
                    }
                    do {
                        uVar2 = *(uint8_t *)(piVar8 + 0x15);
                        LOCK();
                        uVar21 = *(uint8_t *)(piVar8 + 0x15);
                        if (uVar2 == uVar21) {
                            *(uint8_t *)(piVar8 + 0x15) = uVar2 | 2;
                            uVar21 = uVar2;
                        }
                        UNLOCK();
                    } while (uVar2 != uVar21);
                    do {
                        uVar3 = *(uint32_t *)(iVar20 + 0x1c);
                        LOCK();
                        uVar12 = *(uint32_t *)(iVar20 + 0x1c);
                        if (uVar3 == uVar12) {
                            *(uint32_t *)(iVar20 + 0x1c) = uVar3 & 0xffffff7f;
                            uVar12 = uVar3;
                        }
                        UNLOCK();
                    } while (uVar3 != uVar12);
                    LOCK();
                    *(uint8_t *)(iVar20 + 0x2e8) = *(uint8_t *)(iVar20 + 0x2e8) | 0x20;
                    UNLOCK();
                    do {
                        uVar2 = *(uint8_t *)(iVar20 + 0x338);
                        LOCK();
                        uVar21 = *(uint8_t *)(iVar20 + 0x338);
                        if (uVar2 == uVar21) {
                            *(uint8_t *)(iVar20 + 0x338) = uVar2 | 8;
                            uVar21 = uVar2;
                        }
                        UNLOCK();
                    } while (uVar2 != uVar21);
                }
                func_0xffffffff81d12a00(iVar15);
                func_0xffffffff811483d0(iVar17);
            } else {
                func_0xffffffff81d12a00(iVar15);
            }
            goto code_r0xffffffffc024d2be;
        }
code_r0xffffffffc024d153:
        iVar17 = iVar17 + 0xb0;
        func_0xffffffff81d0f850(iVar17);
        iVar14 = func_0xffffffff8136a1c0(arg1, arg2);
        if (iVar14 < 1) goto code_r0xffffffffc024d335;
        iVar11 = func_0xffffffff8138b3a0(iVar6);
        iVar20 = (int64_t)iVar11;
        if (iVar20 != 0) {
code_r0xffffffffc024d197:
            func_0xffffffff811483d0(iVar17);
            goto code_r0xffffffffc024d2e6;
        }
        iVar11 = func_0xffffffff8138b1e0(iVar6);
        iVar20 = (int64_t)iVar11;
        if (iVar20 != 0) goto code_r0xffffffffc024d197;
        iVar15 = *(int64_t *)(arg1 + 8);
        iVar14 = iVar20;
        if ((*(uint8_t *)(arg1 + 0x22) & 2) == 0) {
            var_a0h = sym.hort_read_0xffffffffc024aad0(arg1, piVar7, arg2, iVar15);
            if (var_a0h < 0) {
                func_0xffffffff811483d0(iVar17);
                goto code_r0xffffffffc024d2ef;
            }
            *(int64_t *)(arg1 + 8) = *(int64_t *)(arg1 + 8) + var_a0h;
            func_0xffffffff811483d0(iVar17);
            if (var_a0h != 0) goto code_r0xffffffffc024d3ed;
        } else {
            var_a0h = func_0xffffffff812b2420(arg1, arg2);
            if (var_a0h < 0) {
                func_0xffffffff811483d0(iVar17);
                goto code_r0xffffffffc024d2ef;
            }
            if (*(int64_t *)(arg2 + 0x18) == 0) {
                func_0xffffffff811483d0(iVar17);
                if (var_a0h == 0) goto code_r0xffffffffc024d0d6;
            } else {
                iVar15 = var_a0h + iVar15;
                iVar16 = sym.hort_read_0xffffffffc024aad0(arg1, piVar7, arg2, iVar15);
                if (iVar16 < 0) {
                    func_0xffffffff811483d0(iVar17);
                    iVar20 = iVar16;
                } else {
                    iVar11 = func_0xffffffff812af280(*(undefined8 *)(iVar6 + 0xd8));
                    iVar20 = (int64_t)iVar11;
                    if (iVar20 == 0) {
                        func_0xffffffff812bfaf0
                                  (*(undefined8 *)(iVar6 + 0xd8), iVar15 >> 0xc, iVar15 + iVar16 + -1 >> 0xc);
                        *(int64_t *)(arg1 + 8) = iVar15 + iVar16;
                        var_a0h = var_a0h + iVar16;
                        func_0xffffffff811483d0(iVar17);
                        if (0 < var_a0h) goto code_r0xffffffffc024d3ed;
                        if (var_a0h != 0) goto code_r0xffffffffc024d2ef;
                        goto code_r0xffffffffc024d0d6;
                    }
                    func_0xffffffff811483d0(iVar17);
                }
                if (var_a0h == 0) goto code_r0xffffffffc024d2e6;
            }
code_r0xffffffffc024d3ed:
            iVar14 = var_a0h;
            if ((((*(uint32_t *)(arg1 + 0x20) & 2) != 0) ||
                (iVar17 = **(int64_t **)(*(int64_t *)arg1 + 0xd8),
                (*(uint8_t *)(*(int64_t *)(iVar17 + 0x38) + 0x50) & 0x10) != 0)) ||
               ((*(uint8_t *)(iVar17 + 0x1c) & 1) != 0)) {
                iVar11 = func_0xffffffff813ab360
                                   (*(int64_t *)arg1, *(int64_t *)(arg1 + 8) - var_a0h, *(int64_t *)(arg1 + 8) + -1, 
                                    (*(uint32_t *)(arg1 + 0x20) & 4) == 0);
                iVar20 = (int64_t)iVar11;
                if (iVar11 != 0) goto code_r0xffffffffc024d2e6;
            }
        }
    } else {
        iVar6 = *(int64_t *)(*(int64_t *)arg1 + 0xa8);
        _var_7ch = 0;
        var_40h = 0;
        puVar18 = (uint64_t *)&var_78h;
        for (iVar17 = 8; iVar17 != 0; iVar17 = iVar17 + -1) {
            *puVar18 = (uint64_t)((uint32_t)uVar19 & 1);
            puVar18 = puVar18 + (uint64_t)uVar21 * -2 + 1;
        }
        iVar17 = iVar6 + 0xb0;
        var_80h = 1;
        var_50h = arg1;
        func_0xffffffff81d0f850(iVar17);
        iVar14 = func_0xffffffff8136a1c0(arg1, arg2);
        if (iVar14 < 1) {
            sym.ngh_iov_push_iotlb_0xffffffffc0244270(iVar6);
        } else {
            if ((*(int64_t *)(arg1 + 0x10) == 0) || ((*(uint8_t *)(arg1 + 0x22) & 2) == 0)) {
                iVar14 = sym.fuse_direct_io(&var_80h, arg2, arg1 + 8, 1);
            } else {
                iVar14 = sym.fuse_direct_IO(arg1, arg2);
            }
            sym.ngh_iov_push_iotlb_0xffffffffc0244270(iVar6);
            if (0 < iVar14) {
                sym.fuse_write_update_size(iVar6, *(undefined8 *)(arg1 + 8));
                func_0xffffffff811483d0(iVar17);
                goto code_r0xffffffffc024d0d6;
            }
        }
code_r0xffffffffc024d335:
        func_0xffffffff811483d0(iVar17);
        iVar20 = iVar14;
code_r0xffffffffc024d2e6:
        var_a0h = iVar20;
        iVar14 = var_a0h;
        if (var_a0h < 0) goto code_r0xffffffffc024d2ef;
    }
code_r0xffffffffc024d0d6:
    var_a0h = iVar14;
    iVar17 = func_0xffffffff81192470();
    sym.dule_0xffffffffc02523b0(*(undefined8 *)(iVar4 + 0x498), uVar5, var_a0h, iVar17 - iVar13);
code_r0xffffffffc024d2ef:
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return var_a0h;
    }
    // WARNING: Does not return
    pcVar9 = (code *)invalidInstructionException();
    (*pcVar9)();
}

/* === ops_flags_ioctl @ entry 0xffffffffc0241080 body 0xffffffffc0241086 size 0xb5 (source key_iface.txt) === */
int64_t fcn.ffffffffc0241086(undefined8 placeholder_0, int64_t arg2, int64_t arg3)
{
    code *pcVar1;
    int64_t iVar2;
    uint32_t *puVar3;
    int32_t *piVar4;
    int64_t in_GS_OFFSET;
    undefined4 var_10h;
    undefined2 var_ch [2];
    int64_t var_8h;
    
    var_8h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    if ((int32_t)arg2 == 0x40088200) {
        iVar2 = func_0xffffffff81715de0(&var_10h, arg3, 8);
        if (iVar2 != 0) {
code_r0xffffffffc0241110:
            iVar2 = -0xe;
            goto code_r0xffffffffc02410ea;
        }
        piVar4 = (int32_t *)sym.vs_get_gvs_pflag(var_10h, var_ch[0]);
        if (piVar4 != (int32_t *)0x0) {
            iVar2 = (int64_t)*piVar4;
            goto code_r0xffffffffc02410ea;
        }
    } else if ((int32_t)arg2 == 0x40088201) {
        iVar2 = func_0xffffffff81715de0(&var_10h, arg3, 8);
        if (iVar2 != 0) goto code_r0xffffffffc0241110;
        if (var_ch[1] < 3) {
            puVar3 = (uint32_t *)sym.vs_get_gvs_pflag(var_10h, var_ch[0]);
            if (puVar3 != (uint32_t *)0x0) {
                *puVar3 = (uint32_t)var_ch[1];
                iVar2 = 0;
                goto code_r0xffffffffc02410ea;
            }
        }
    }
    iVar2 = -0x16;
code_r0xffffffffc02410ea:
    if (var_8h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return iVar2;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

// WARNING: Removing unreachable block (ram,0xffffffffc024e497)
// WARNING: Removing unreachable block (ram,0xffffffffc024e781)
// WARNING: Removing unreachable block (ram,0xffffffffc024e795)
// WARNING: Removing unreachable block (ram,0xffffffffc024e7a1)
// WARNING: Removing unreachable block (ram,0xffffffffc024ed50)
// WARNING: Removing unreachable block (ram,0xffffffffc024ed68)
// WARNING: Removing unreachable block (ram,0xffffffffc024ed78)
// WARNING: Removing unreachable block (ram,0xffffffffc024ed86)
// WARNING: Removing unreachable block (ram,0xffffffffc024eda8)
// WARNING: Removing unreachable block (ram,0xffffffffc024e7b0)
// WARNING: Removing unreachable block (ram,0xffffffffc024ec01)
// WARNING: Removing unreachable block (ram,0xffffffffc024ec0e)
// WARNING: Removing unreachable block (ram,0xffffffffc024ec1b)
// WARNING: Removing unreachable block (ram,0xffffffffc024ec89)
// WARNING: Removing unreachable block (ram,0xffffffffc024efba)
// WARNING: Removing unreachable block (ram,0xffffffffc024ec92)
// WARNING: Removing unreachable block (ram,0xffffffffc024eca2)
// WARNING: Removing unreachable block (ram,0xffffffffc024ecbc)
// WARNING: Removing unreachable block (ram,0xffffffffc024e7fe)
// WARNING: Removing unreachable block (ram,0xffffffffc024eed2)
// WARNING: Removing unreachable block (ram,0xffffffffc024e80b)
// WARNING: Removing unreachable block (ram,0xffffffffc024edc2)
// WARNING: Removing unreachable block (ram,0xffffffffc024edeb)
// WARNING: Removing unreachable block (ram,0xffffffffc024e825)
// WARNING: Removing unreachable block (ram,0xffffffffc024e83c)
// WARNING: Removing unreachable block (ram,0xffffffffc024e847)
// WARNING: Removing unreachable block (ram,0xffffffffc024eb30)
// WARNING: Removing unreachable block (ram,0xffffffffc024e850)
// WARNING: Removing unreachable block (ram,0xffffffffc024e859)
// WARNING: Removing unreachable block (ram,0xffffffffc024e868)
// WARNING: Removing unreachable block (ram,0xffffffffc024e88e)
// WARNING: Removing unreachable block (ram,0xffffffffc024e891)
// WARNING: Removing unreachable block (ram,0xffffffffc024e8b1)
// WARNING: Removing unreachable block (ram,0xffffffffc024e8bd)
// WARNING: Removing unreachable block (ram,0xffffffffc024e8cf)
// WARNING: Removing unreachable block (ram,0xffffffffc024e8df)
// WARNING: Removing unreachable block (ram,0xffffffffc024e8ed)
// WARNING: Removing unreachable block (ram,0xffffffffc024e907)
// WARNING: Removing unreachable block (ram,0xffffffffc024e89d)
// WARNING: Removing unreachable block (ram,0xffffffffc024e9f1)
// WARNING: Removing unreachable block (ram,0xffffffffc024ecd5)
// WARNING: Removing unreachable block (ram,0xffffffffc024efd1)
// WARNING: Removing unreachable block (ram,0xffffffffc024ece0)
// WARNING: Removing unreachable block (ram,0xffffffffc024e9fd)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea0c)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea1f)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea31)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea41)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea4f)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea6d)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea01)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea86)
// WARNING: Removing unreachable block (ram,0xffffffffc024ea88)
// WARNING: [rz-ghidra] Detected overlap for variable var_10ch
// WARNING: [rz-ghidra] Detected overlap for variable var_12ch
// WARNING: [rz-ghidra] Detected overlap for variable var_fch
// WARNING: [rz-ghidra] Detected overlap for variable var_c4h
// WARNING: [rz-ghidra] Detected overlap for variable var_f8h
// WARNING: [rz-ghidra] Detected overlap for variable var_c0h
// WARNING: [rz-ghidra] Detected overlap for variable var_c2h
// WARNING: [rz-ghidra] Detected overlap for variable var_128h
// WARNING: [rz-ghidra] Detected overlap for variable var_124h
// WARNING: [rz-ghidra] Detected overlap for variable var_120h
// WARNING: [rz-ghidra] Detected overlap for variable var_11ch

/* === fuse_conn_congestion_threshold_read @ entry 0xffffffffc0241740 body 0xffffffffc0241746 size 0xb9 (source key_iface.txt) === */
undefined8 fcn.ffffffffc0241746(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4)
{
    undefined4 uVar1;
    code *pcVar2;
    int32_t iVar3;
    int64_t iVar4;
    undefined8 uVar5;
    int64_t in_GS_OFFSET;
    undefined auStack_50 [32];
    int64_t var_30h;
    
    var_30h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    sym.ngh_iov_push_iotlb_0xffffffffc0258bc0();
    if (*(int64_t *)(*(int64_t *)(arg1 + 0xa8) + 0x260) == 0) {
        sym.unlock_fuse_mutex();
    } else {
        iVar4 = sym.fuse_conn_get();
        sym.unlock_fuse_mutex();
        if (iVar4 != 0) {
            uVar1 = *(undefined4 *)(iVar4 + 0x11c);
            sym.fuse_conn_put(iVar4);
            iVar3 = func_0xffffffff81cf90c0(auStack_50, 0xffffffffc02adbbf, uVar1);
            uVar5 = func_0xffffffff8139c970(arg2, arg3, arg4, auStack_50, (int64_t)iVar3);
            goto code_r0xffffffffc02417cf;
        }
    }
    uVar5 = 0;
code_r0xffffffffc02417cf:
    if (var_30h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    // WARNING: Does not return
    pcVar2 = (code *)invalidInstructionException();
    (*pcVar2)();
}

// WARNING: [rz-ghidra] Removing arg arg_11ch because it doesn't fit into ProtoModel

/* === fuse_conn_congestion_threshold_write @ entry 0xffffffffc02419c0 body 0xffffffffc02419c6 size 0xeb (source key_iface.txt) === */
int64_t fcn.ffffffffc02419c6(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4, int64_t arg_a8h)
{
    code *pcVar1;
    uint32_t uVar2;
    char cVar3;
    int32_t iVar4;
    int64_t iVar5;
    uint64_t uVar6;
    uint64_t uVar7;
    int64_t unaff_R13;
    int64_t in_GS_OFFSET;
    int64_t var_30h;
    int64_t var_28h;
    
    uVar2 = *(uint32_t *)0xffffffffc0282658;
    uVar7 = (uint64_t)*(uint32_t *)0xffffffffc0282658;
    var_28h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    if (*(int64_t *)arg4 == 0) {
        iVar4 = func_0xffffffff81718320(arg2, arg3, 0, &var_30h);
        if (iVar4 == 0) {
            cVar3 = func_0xffffffff810ec0e0(0x15);
            uVar6 = 0xffff;
            if (uVar2 < 0x10000) {
                uVar6 = uVar7;
            }
            if (cVar3 != '\0') {
                uVar6 = 0xffff;
            }
            unaff_R13 = var_30h;
            if (uVar6 < (uint64_t)var_30h) goto code_r0xffffffffc0241a96;
        } else {
            arg3 = (int64_t)iVar4;
        }
        if (0 < arg3) {
            sym.ngh_iov_push_iotlb_0xffffffffc0258bc0();
            if (*(int64_t *)(*(int64_t *)(arg1 + 0xa8) + 0x260) == 0) {
                sym.unlock_fuse_mutex();
            } else {
                iVar5 = sym.fuse_conn_get();
                sym.unlock_fuse_mutex();
                if (iVar5 != 0) {
                    *(int32_t *)(iVar5 + 0x11c) = (int32_t)unaff_R13;
                    sym.fuse_conn_put(iVar5);
                }
            }
        }
    } else {
code_r0xffffffffc0241a96:
        arg3 = -0x16;
    }
    if (var_28h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return arg3;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

// WARNING: [rz-ghidra] Removing arg arg_428h because it doesn't fit into ProtoModel

/* === icache_count_read @ entry 0xffffffffc0241800 body 0xffffffffc0241806 size 0xd5 (source key_iface.txt) === */
undefined8 fcn.ffffffffc0241806(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4, int64_t arg_a8h)
{
    code *pcVar1;
    int32_t iVar2;
    int64_t iVar3;
    undefined8 uVar4;
    int64_t iVar5;
    int64_t in_GS_OFFSET;
    undefined auStack_58 [32];
    int64_t var_38h;
    
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    sym.ngh_iov_push_iotlb_0xffffffffc0258bc0();
    if (*(int64_t *)(*(int64_t *)(arg1 + 0xa8) + 0x260) == 0) {
        sym.unlock_fuse_mutex();
    } else {
        iVar3 = sym.fuse_conn_get();
        sym.unlock_fuse_mutex();
        if (iVar3 != 0) {
            iVar5 = 0;
            if (*(int64_t *)arg4 == 0) {
                uVar4 = sym._vqs_freeze_0xffffffffc0257830(*(undefined8 *)(iVar3 + 0x428));
                iVar2 = func_0xffffffff81cf90c0(auStack_58, 0xffffffffc02adbc3, uVar4);
                iVar5 = (int64_t)iVar2;
            }
            sym.fuse_conn_put(iVar3);
            uVar4 = func_0xffffffff8139c970(arg2, arg3, arg4, auStack_58, iVar5);
            goto code_r0xffffffffc0241881;
        }
    }
    uVar4 = 0xffffffffffffffea;
code_r0xffffffffc0241881:
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar4;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === icache_scan_write @ entry 0xffffffffc02418e0 body 0xffffffffc02418e6 size 0xda (source key_iface.txt) === */
int64_t fcn.ffffffffc02418e6(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4)
{
    code *pcVar1;
    int32_t iVar2;
    int64_t iVar3;
    int64_t in_GS_OFFSET;
    int64_t var_30h;
    int64_t var_28h;
    
    var_28h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    sym.ngh_iov_push_iotlb_0xffffffffc0258bc0();
    if (*(int64_t *)(*(int64_t *)(arg1 + 0xa8) + 0x260) == 0) {
        sym.unlock_fuse_mutex();
    } else {
        iVar3 = sym.fuse_conn_get();
        sym.unlock_fuse_mutex();
        if (iVar3 != 0) {
            if (*(int64_t *)arg4 == 0) {
                iVar2 = func_0xffffffff81718320(arg2, arg3, 0, &var_30h);
                if (iVar2 == 0) {
                    var_30h = sym.virtio_fs_put_0xffffffffc0257a00(*(undefined8 *)(iVar3 + 0x428), var_30h);
                    sym.fuse_conn_put(iVar3);
                } else {
                    sym.fuse_conn_put(iVar3);
                    arg3 = (int64_t)iVar2;
                }
                goto code_r0xffffffffc024194f;
            }
            sym.fuse_conn_put(iVar3);
        }
    }
    arg3 = -0x16;
code_r0xffffffffc024194f:
    if (var_28h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return arg3;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === req_stats_write @ entry 0xffffffffc0241d60 body 0xffffffffc0241d66 size 0x71 (source key_iface.txt) === */
uint64_t fcn.ffffffffc0241d66(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4)
{
    int32_t iVar1;
    uint64_t uVar2;
    
    if (arg3 != 0) {
        if ((uint64_t)arg3 < 0x1000) {
            uVar2 = func_0xffffffff812cfa90(arg2, arg3);
            if (uVar2 < 0xfffffffffffff001) {
                iVar1 = sym.latency_exec_queries(arg1, uVar2);
                func_0xffffffff812dc810(uVar2);
                uVar2 = (int64_t)iVar1;
                if (-1 < iVar1) {
                    *(int64_t *)arg4 = *(int64_t *)arg4 + arg3;
                    uVar2 = arg3;
                }
            }
        } else {
            uVar2 = 0xfffffffffffffff9;
        }
        return uVar2;
    }
    return 0;
}

// WARNING: [rz-ghidra] Detected overlap for variable var_10h

/* === stats_show @ entry 0xffffffffc0241160 body 0xffffffffc0241166 size 0x2e1 (source key2.txt) === */
undefined8 fcn.ffffffffc0241166(int64_t arg1, int64_t arg_10h, int64_t arg_a8h)
{
    uint32_t uVar1;
    undefined8 *puVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t iVar5;
    int64_t *piVar6;
    undefined8 uVar7;
    int64_t iVar8;
    int64_t iVar9;
    int64_t *piVar10;
    int32_t iVar11;
    int64_t iVar12;
    undefined8 *puVar13;
    uint32_t uVar14;
    int64_t *piVar15;
    uint8_t uVar16;
    int64_t var_40h;
    int64_t var_38h;
    
    uVar16 = 0;
    puVar2 = (undefined8 *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fc08, 0xcc0, 0x11a8);
    if (puVar2 == (undefined8 *)0x0) {
        uVar7 = 0xfffffff4;
    } else {
        iVar3 = *(int64_t *)(arg1 + 0x68);
        sym.ngh_iov_push_iotlb_0xffffffffc0258bc0();
        if (*(int64_t *)(*(int64_t *)(iVar3 + 0xa8) + 0x260) == 0) {
            sym.unlock_fuse_mutex();
        } else {
            iVar3 = sym.fuse_conn_get();
            sym.unlock_fuse_mutex();
            if (iVar3 != 0) {
                iVar11 = 0;
                puVar13 = puVar2;
                for (iVar8 = 0x235; iVar8 != 0; iVar8 = iVar8 + -1) {
                    *puVar13 = 0;
                    puVar13 = puVar13 + (uint64_t)uVar16 * -2 + 1;
                }
                piVar15 = puVar2 + 0x226;
                uVar14 = *(uint32_t *)0xffffffff82b73430;
                while (uVar1 = func_0xffffffff81712350(0xffffffff82b732a0, uVar14, (int64_t)iVar11),
                      uVar14 = *(uint32_t *)0xffffffff82b73430, uVar1 < *(uint32_t *)0xffffffff82b73430) {
                    iVar12 = 0x28;
                    iVar8 = 0x30;
                    iVar9 = *(int64_t *)(iVar3 + 0x178) + *(int64_t *)((int64_t)(int32_t)uVar1 * 8 + -0x7dcb2280);
                    do {
                        iVar4 = iVar12 + -0x28;
                        do {
                            *(int64_t *)((int64_t)puVar2 + iVar4) =
                                 *(int64_t *)((int64_t)puVar2 + iVar4) + *(int64_t *)(iVar9 + iVar4);
                            iVar4 = iVar4 + 8;
                        } while (iVar4 != iVar12);
                        iVar4 = iVar8 + -0x30;
                        do {
                            iVar5 = iVar4;
                            piVar6 = (int64_t *)((int64_t)puVar2 + iVar5 + 2000);
                            *piVar6 = *piVar6 + *(int64_t *)(iVar9 + 2000 + iVar5);
                            iVar4 = iVar5 + 8;
                        } while (iVar4 != iVar8);
                        iVar8 = iVar5 + 0x38;
                        iVar12 = iVar12 + 0x28;
                    } while (iVar4 != 0x960);
                    piVar6 = piVar15;
                    piVar10 = (int64_t *)(iVar9 + 0x1130);
                    do {
                        *piVar6 = *piVar6 + *piVar10;
                        piVar6[5] = piVar6[5] + piVar10[5];
                        piVar6[10] = piVar6[10] + piVar10[10];
                        piVar6 = piVar6 + 1;
                        piVar10 = piVar10 + 1;
                    } while (piVar6 != puVar2 + 0x22b);
                    iVar11 = uVar1 + 1;
                }
                func_0xffffffff81398910(arg1, 0xffffffffc02adb95);
                do {
                    iVar8 = *piVar15;
                    piVar15 = piVar15 + 1;
                    func_0xffffffff81399010(arg1, 0xffffffffc02adb9e, iVar8);
                } while (piVar15 != puVar2 + 0x22b);
                func_0xffffffff81398910(arg1, 0xffffffffc02adba3);
                do {
                    iVar8 = *piVar15;
                    piVar15 = piVar15 + 1;
                    func_0xffffffff81399010(arg1, 0xffffffffc02adb9e, iVar8);
                } while (piVar15 != puVar2 + 0x230);
                func_0xffffffff81398910(arg1, 0xffffffffc02adbaa);
                do {
                    iVar8 = *piVar15;
                    piVar15 = piVar15 + 1;
                    func_0xffffffff81399010(arg1, 0xffffffffc02adb9e, iVar8);
                } while (piVar15 != puVar2 + 0x235);
                func_0xffffffff81398910(arg1, 0xffffffffc02adbb2);
                piVar15 = puVar2 + 9;
                var_40h = 1;
                puVar13 = puVar2;
                do {
                    piVar6 = piVar15 + -4;
                    func_0xffffffff81399010
                              (arg1, 0xffffffffc02adbb4, var_40h & 0xffffffff, 
                               *(undefined8 *)(iVar3 + 0x180 + var_40h * 8), 
                               *(undefined4 *)(iVar3 + 0x310 + var_40h * 4));
                    do {
                        func_0xffffffff81399010(arg1, 0xffffffffc02adb9e, *piVar6 - piVar6[1]);
                        piVar6 = piVar6 + 1;
                    } while (piVar6 != piVar15);
                    iVar8 = 0;
                    do {
                        iVar9 = iVar8 + 0x100;
                        iVar8 = iVar8 + 1;
                        func_0xffffffff81399010(arg1, 0xffffffffc02adb9e, puVar13[iVar9]);
                    } while (iVar8 != 6);
                    piVar15 = piVar15 + 5;
                    func_0xffffffff81398910(arg1, 0xffffffffc02adbb2);
                    var_40h = var_40h + 1;
                    puVar13 = puVar13 + 6;
                } while (var_40h != 0x32);
                sym.fuse_conn_put(iVar3);
                func_0xffffffff812dc810(puVar2);
                return 0;
            }
        }
        func_0xffffffff812dc810(puVar2);
        uVar7 = 0xffffffed;
    }
    return uVar7;
}

// WARNING: [rz-ghidra] Removing arg arg_3d8h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_3f0h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_468h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_24h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_3ch because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_44h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Detected overlap for variable arg_11ch
// WARNING: [rz-ghidra] Detected overlap for variable arg_124h
// WARNING: [rz-ghidra] Detected overlap for variable arg_13ch
// WARNING: [rz-ghidra] Detected overlap for variable arg_164h
// WARNING: [rz-ghidra] Detected overlap for variable arg_165h
// WARNING: [rz-ghidra] Detected overlap for variable arg_166h
// WARNING: [rz-ghidra] Detected overlap for variable arg_167h
// WARNING: [rz-ghidra] Detected overlap for variable arg_169h
// WARNING: [rz-ghidra] Detected overlap for variable arg_16ah
// WARNING: [rz-ghidra] Detected overlap for variable arg_16bh
// WARNING: [rz-ghidra] Detected overlap for variable arg_16dh
// WARNING: [rz-ghidra] Removing arg arg_4b0h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_4c8h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_4ch because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_428h because it doesn't fit into ProtoModel

undefined8

/* === dbg_status_show @ entry 0xffffffffc0242200 body 0xffffffffc0242206 size 0x978 (source key2.txt) === */
undefined8
fcn.ffffffffc0242206
          (int64_t arg1, int64_t arg_70h, int64_t arg_80h, int64_t arg_a0h, int64_t arg_a8h, int64_t arg_b0h,
          int64_t arg_118h, int64_t arg_120h, int64_t arg_138h, int64_t arg_160h, int64_t arg_168h)
{
    undefined8 *puVar1;
    int64_t iVar2;
    uint32_t uVar3;
    int64_t iVar4;
    int32_t iVar5;
    int32_t iVar6;
    int32_t iVar7;
    
    iVar4 = *(int64_t *)(arg1 + 0x68);
    sym.ngh_iov_push_iotlb_0xffffffffc0258bc0();
    if (*(int64_t *)(*(int64_t *)(iVar4 + 0xa8) + 0x260) == 0) {
        sym.unlock_fuse_mutex();
    } else {
        iVar4 = sym.fuse_conn_get();
        sym.unlock_fuse_mutex();
        if (iVar4 != 0) {
            iVar5 = 0;
            func_0xffffffff81d12960(iVar4 + 0x138);
            for (puVar1 = *(undefined8 **)(iVar4 + 0x128); (undefined8 *)(iVar4 + 0x128) != puVar1;
                puVar1 = (undefined8 *)*puVar1) {
                iVar5 = iVar5 + 1;
            }
            func_0xffffffff81d12a00(iVar4 + 0x138);
            func_0xffffffff81398910(arg1, 0xffffffffc02adbe9);
            func_0xffffffff81399010(arg1, 0xffffffffc02adbf5, *(undefined4 *)(iVar4 + 0x3d8));
            func_0xffffffff81399010(arg1, 0xffffffffc02adc01, *(undefined4 *)(iVar4 + 0x3f0));
            func_0xffffffff81399010(arg1, 0xffffffffc02adc12, *(undefined4 *)(iVar4 + 0x468));
            func_0xffffffff81399010
                      (arg1, 0xffffffffc02adc24, *(undefined4 *)(iVar4 + 0x20), *(undefined4 *)(iVar4 + 0x24));
            func_0xffffffff81399010
                      (arg1, 0xffffffffc02adc37, *(undefined4 *)(iVar4 + 0x38), *(undefined4 *)(iVar4 + 0x3c));
            func_0xffffffff81399010
                      (arg1, 0xffffffffc0297e28, *(undefined4 *)(iVar4 + 0x40), *(undefined4 *)(iVar4 + 0x44));
            func_0xffffffff81399010(arg1, 0xffffffffc02adc55, *(undefined4 *)(iVar4 + 0x118));
            func_0xffffffff81399010(arg1, 0xffffffffc02adc6a, *(undefined4 *)(iVar4 + 0x11c));
            func_0xffffffff81399010(arg1, 0xffffffffc02adc85, *(undefined4 *)(iVar4 + 0x120));
            func_0xffffffff81399010(arg1, 0xffffffffc02adc9a, *(undefined4 *)(iVar4 + 0x124));
            func_0xffffffff81399010(arg1, 0xffffffffc02adcb2, iVar5);
            func_0xffffffff81399010(arg1, 0xffffffffc02adcc7, *(undefined4 *)(iVar4 + 0x13c));
            func_0xffffffff81399010(arg1, 0xffffffffc02adcd9, *(undefined4 *)(iVar4 + 0x140));
            func_0xffffffff81399010(arg1, 0xffffffffc02adce7, *(undefined4 *)(iVar4 + 0x160));
            func_0xffffffff81399010(arg1, 0xffffffffc02adcf7, *(undefined *)(iVar4 + 0x164));
            func_0xffffffff81399010(arg1, 0xffffffffc02add05, *(uint8_t *)(iVar4 + 0x165) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add16, *(uint8_t *)(iVar4 + 0x165) >> 1 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add26, *(uint8_t *)(iVar4 + 0x165) >> 2 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add37, *(uint8_t *)(iVar4 + 0x165) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add47, *(uint8_t *)(iVar4 + 0x165) >> 4 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add5c, *(uint8_t *)(iVar4 + 0x165) >> 5 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add71, *(uint8_t *)(iVar4 + 0x165) >> 6 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02add87, *(uint8_t *)(iVar4 + 0x165) >> 7);
            func_0xffffffff81399010(arg1, 0xffffffffc02add9d, *(uint8_t *)(iVar4 + 0x166) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02addb3, *(uint8_t *)(iVar4 + 0x166) >> 1 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02addc9, *(uint8_t *)(iVar4 + 0x166) >> 2 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02addde, *(uint8_t *)(iVar4 + 0x166) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02addec, *(uint8_t *)(iVar4 + 0x166) >> 4 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02addfd, *(uint8_t *)(iVar4 + 0x166) >> 5 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade0c, *(uint8_t *)(iVar4 + 0x166) >> 6 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade1e, *(uint8_t *)(iVar4 + 0x166) >> 7);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade2d, *(uint8_t *)(iVar4 + 0x167) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade3f, *(uint8_t *)(iVar4 + 0x167) >> 1 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade51, *(uint8_t *)(iVar4 + 0x167) >> 2 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade64, *(uint8_t *)(iVar4 + 0x167) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade79, *(uint8_t *)(iVar4 + 0x167) >> 4 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade87, *(uint8_t *)(iVar4 + 0x167) >> 5 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ade97, *(uint8_t *)(iVar4 + 0x167) >> 6 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adea7, *(uint8_t *)(iVar4 + 0x167) >> 7);
            func_0xffffffff81399010(arg1, 0xffffffffc02adeba, *(uint8_t *)(iVar4 + 0x168) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adec8, *(uint8_t *)(iVar4 + 0x168) >> 1 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02aded6, *(uint8_t *)(iVar4 + 0x168) >> 2 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adee7, *(uint8_t *)(iVar4 + 0x168) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adef7, *(uint8_t *)(iVar4 + 0x168) >> 4 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf06, *(uint8_t *)(iVar4 + 0x168) >> 5 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf19, *(uint8_t *)(iVar4 + 0x168) >> 6 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf2a, *(uint8_t *)(iVar4 + 0x168) >> 7);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf40, *(uint8_t *)(iVar4 + 0x169) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf5a, *(uint8_t *)(iVar4 + 0x169) >> 1 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf6f, *(uint8_t *)(iVar4 + 0x169) >> 2 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf86, *(uint8_t *)(iVar4 + 0x169) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adf96, *(uint8_t *)(iVar4 + 0x169) >> 4 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adfa5, *(uint8_t *)(iVar4 + 0x169) >> 5 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adfb5, *(uint8_t *)(iVar4 + 0x169) >> 6 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adfcf, *(uint8_t *)(iVar4 + 0x169) >> 7);
            func_0xffffffff81399010(arg1, 0xffffffffc02adfe1, *(uint8_t *)(iVar4 + 0x16a) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02adffa, *(uint8_t *)(iVar4 + 0x16a) >> 1 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae008, *(uint8_t *)(iVar4 + 0x16a) >> 2 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae01b, *(uint8_t *)(iVar4 + 0x16a) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae032, *(uint8_t *)(iVar4 + 0x16a) >> 4 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae048, *(uint8_t *)(iVar4 + 0x16a) >> 6 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae05d, *(uint8_t *)(iVar4 + 0x16b) >> 3 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae070, *(undefined *)(iVar4 + 0x16d));
            iVar2 = *(int64_t *)(iVar4 + 0x4b0);
            if (iVar2 == 0) {
                iVar5 = 0;
            } else {
                iVar5 = 0;
                iVar7 = 0;
                while (uVar3 = func_0xffffffff81712350
                                         (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, (int64_t)iVar7),
                      uVar3 < *(uint32_t *)0xffffffff82b73430) {
                    iVar7 = uVar3 + 1;
                    iVar5 = iVar5 + *(int32_t *)(*(int64_t *)((int64_t)(int32_t)uVar3 * 8 + -0x7dcb2280) + iVar2);
                }
            }
            func_0xffffffff81399010(arg1, 0xffffffffc02ae082, iVar5);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae094, *(uint8_t *)(iVar4 + 0x16b) >> 5 & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae0a6, (uint32_t)*(undefined8 *)(iVar4 + 0x4c8) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae0b8, (uint32_t)(*(uint64_t *)(iVar4 + 0x4c8) >> 1) & 1);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae0c9, (uint32_t)(*(uint64_t *)(iVar4 + 0x4c8) >> 2) & 1);
            if (((*(uint8_t *)(iVar4 + 0x16b) & 0x10) == 0) && (iVar4 != -0x48)) {
                iVar5 = 0;
                func_0xffffffff81d12960(iVar4 + 0x4c);
                for (puVar1 = *(undefined8 **)(iVar4 + 0x70); puVar1 != (undefined8 *)(iVar4 + 0x70);
                    puVar1 = (undefined8 *)*puVar1) {
                    iVar5 = iVar5 + 1;
                }
                iVar7 = 0;
                for (puVar1 = *(undefined8 **)(iVar4 + 0x80); (undefined8 *)(iVar4 + 0x80) != puVar1;
                    puVar1 = (undefined8 *)*puVar1) {
                    iVar7 = iVar7 + 1;
                }
                iVar6 = 0;
                for (iVar2 = *(int64_t *)(iVar4 + 0xa0); iVar2 != 0; iVar2 = *(int64_t *)(iVar2 + 0x10)) {
                    iVar6 = iVar6 + 1;
                }
                func_0xffffffff81d12a00(iVar4 + 0x4c);
                func_0xffffffff81398910(arg1, 0xffffffffc02ae0dc);
                func_0xffffffff81399010(arg1, 0xffffffffc02ae0ec, iVar5);
                func_0xffffffff81399010(arg1, 0xffffffffc02ae101, iVar7);
                func_0xffffffff81399010(arg1, 0xffffffffc02ae117, iVar6);
                func_0xffffffff81399010(arg1, 0xffffffffc02ae12b, *(undefined4 *)(iVar4 + 0xb0));
            }
            iVar2 = *(int64_t *)(iVar4 + 0x428);
            func_0xffffffff81398910(arg1, 0xffffffffc02ae13f);
            func_0xffffffff81399010(arg1, 0xffffffffc02ae14d, *(undefined4 *)(iVar2 + 0x10));
            func_0xffffffff81399010(arg1, 0xffffffffc02ae159, *(undefined8 *)(iVar2 + 0x50));
            func_0xffffffff81399010(arg1, 0xffffffffc02ae16a, *(undefined8 *)(iVar2 + 0x58));
            func_0xffffffff81399010(arg1, 0xffffffffc02ae17c, *(undefined8 *)(iVar2 + 0x60));
            func_0xffffffff81399010(arg1, 0xffffffffc02ae18d, *(undefined4 *)(iVar2 + 0x98));
            func_0xffffffff81399010(arg1, 0xffffffffc02ae19b, *(undefined4 *)(iVar2 + 0x9c));
            sym.fc_call_show_status(iVar4, arg1);
            sym.fuse_conn_put(iVar4);
            return 0;
        }
    }
    return 0xffffffed;
}

/* === vduse_init @ entry 0xffffffffc02728d0 body 0xffffffffc02728d6 size 0xc8e (source key2.txt) === */
uint64_t fcn.ffffffffc02728d6(int64_t arg_c0h, int64_t arg_c8h, int64_t arg_100h)
{
    undefined8 *puVar1;
    uint64_t uVar2;
    bool bVar3;
    int64_t *piVar4;
    bool bVar5;
    uint32_t uVar6;
    int32_t iVar7;
    int64_t iVar8;
    undefined8 uVar9;
    uint64_t uVar10;
    int64_t *piVar11;
    
    if (*(uint64_t *)0xffffffffc027e0f0 <= *(uint64_t *)0xffffffffc027e0f8) {
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c840, 0xffffffffc0295e98);
            if (iVar7 != 0) {
                func_0xffffffff811545a0
                          (0xffffffffc029d9a8, 0xffffffffc0295e98, *(uint64_t *)0xffffffffc027e0f8, 
                           *(uint64_t *)0xffffffffc027e0f0);
            }
            LOCK();
            piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar11 = *piVar11 + 1;
            UNLOCK();
        }
        return 0xffffffea;
    }
    *(int64_t **)0xffffffffc028a748 =
         (int64_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbe8, 0xdc0, 0x128);
    if (*(int64_t **)0xffffffffc028a748 == (int64_t *)0x0) {
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c800, 0xffffffffc0295e98);
            if (iVar7 != 0) {
                func_0xffffffff811545a0(0xffffffffc029d9f8, 0xffffffffc0295e98);
            }
            LOCK();
            piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar11 = *piVar11 + 1;
            UNLOCK();
        }
        return 0xfffffff4;
    }
    func_0xffffffff81147790(*(int64_t **)0xffffffffc028a748 + 2, 0xffffffffc02aef14, 0xffffffffc028a748);
    piVar4 = *(int64_t **)0xffffffffc028a748;
    piVar11 = *(int64_t **)0xffffffffc028a748 + 6;
    (*(int64_t **)0xffffffffc028a748)[9] = 0;
    piVar4[6] = (int64_t)piVar11;
    piVar4[7] = (int64_t)piVar11;
    piVar4[0x1d] = (int64_t)(piVar4 + 0x1d);
    piVar4[0x1e] = (int64_t)(piVar4 + 0x1d);
    piVar4[8] = 0x400000500000000;
    iVar8 = func_0xffffffff812cf470(0xffffffffc02aef26, 0xcc0);
    *piVar4 = iVar8;
    piVar11 = *(int64_t **)0xffffffffc028a748;
    iVar8 = func_0xffffffff812cf470(0xffffffffc02aef31, 0xcc0);
    piVar11[1] = iVar8;
    piVar11 = *(int64_t **)0xffffffffc028a748;
    if ((**(int64_t **)0xffffffffc028a748 == 0) || ((*(int64_t **)0xffffffffc028a748)[1] == 0)) {
        if ((2 < *(uint32_t *)0xffffffffc0277788) &&
           ((*(int64_t *)0xffffffffc028a670 != 0 && (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)))) {
            iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c7c0, 0xffffffffc0295e98);
            if (iVar7 != 0) {
                func_0xffffffff811545a0(0xffffffffc029da28, 0xffffffffc0295e98);
            }
code_r0xffffffffc0272d69:
            LOCK();
            piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar11 = *piVar11 + 1;
            UNLOCK();
            uVar10 = 0xfffffff4;
            bVar3 = false;
            goto code_r0xffffffffc0272d96;
        }
code_r0xffffffffc0272d8e:
        uVar10 = 0xfffffff4;
        bVar3 = false;
code_r0xffffffffc0272d96:
        bVar5 = bVar3;
        if ((*(int64_t **)0xffffffffc028a748)[0x1f] != 0) {
code_r0xffffffffc0272da2:
            bVar3 = bVar5;
            sym.vduse_global_iovad_destroy();
        }
    } else {
        iVar8 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc0, 0xdc0, 0x10);
        piVar11[0x20] = iVar8;
        puVar1 = (undefined8 *)(*(int64_t **)0xffffffffc028a748)[0x20];
        if (puVar1 == (undefined8 *)0x0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c600, 0xffffffffc0295e80);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029da58, 0xffffffffc0295e80);
                }
                goto code_r0xffffffffc0272d69;
            }
            goto code_r0xffffffffc0272d8e;
        }
        uVar9 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0xdc0, 0x28);
        piVar11 = *(int64_t **)0xffffffffc028a748;
        *puVar1 = uVar9;
        if (*(int64_t *)piVar11[0x20] == 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c5c0, 0xffffffffc0295e80);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029da90, 0xffffffffc0295e80);
                }
code_r0xffffffffc0272f79:
                LOCK();
                piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar11 = *piVar11 + 1;
                UNLOCK();
            }
code_r0xffffffffc0272f8d:
            sym.vgvs_clean_vq_attrs();
            uVar10 = 0xfffffff4;
            bVar3 = false;
            goto code_r0xffffffffc0272d96;
        }
        iVar8 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0xdc0, 0x28);
        piVar11[0x18] = iVar8;
        puVar1 = (undefined8 *)(*(int64_t **)0xffffffffc028a748)[0x18];
        if (puVar1 == (undefined8 *)0x0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c580, 0xffffffffc0295e80);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029dac8, 0xffffffffc0295e80);
                }
                goto code_r0xffffffffc0272f79;
            }
            goto code_r0xffffffffc0272f8d;
        }
        uVar9 = sym._show_0xffffffffc026c400(0xffffffffc02aef44, 0x1a4);
        *puVar1 = uVar9;
        iVar8 = (*(int64_t **)0xffffffffc028a748)[0x18];
        uVar9 = sym._show_0xffffffffc026c400(0xffffffffc02aef51, 0x80);
        *(undefined8 *)(iVar8 + 8) = uVar9;
        iVar8 = (*(int64_t **)0xffffffffc028a748)[0x18];
        uVar9 = sym._show_0xffffffffc026c400(0xffffffffc02aef5c, 0x80);
        *(undefined8 *)(iVar8 + 0x10) = uVar9;
        iVar8 = (*(int64_t **)0xffffffffc028a748)[0x18];
        uVar9 = sym._show_0xffffffffc026c400(0xffffffffc02aef61, 0x1a4);
        piVar11 = *(int64_t **)0xffffffffc028a748;
        *(undefined8 *)(iVar8 + 0x18) = uVar9;
        uVar10 = 0;
        do {
            if (*(int64_t *)(piVar11[0x18] + uVar10 * 8) == 0) {
                if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc0272f8d;
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c540, 0xffffffffc0295e80);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029db00, 0xffffffffc0295e80, uVar10 & 0xffffffff);
                }
                goto code_r0xffffffffc0272f79;
            }
            uVar10 = uVar10 + 1;
        } while (uVar10 != 4);
        *(int64_t *)(*(int64_t *)piVar11[0x20] + 0x18) = piVar11[0x18];
        iVar8 = func_0xffffffff812cf470(0xffffffffc02aef6c, 0xcc0);
        piVar4 = *(int64_t **)0xffffffffc028a748;
        piVar11[0x19] = iVar8;
        iVar8 = func_0xffffffff812cf470(0xffffffffc02aef77, 0xcc0);
        piVar4[0x1a] = iVar8;
        piVar11 = *(int64_t **)0xffffffffc028a748;
        iVar8 = func_0xffffffff812cf470(0xffffffffc02aef8b, 0xcc0);
        piVar11[0x1b] = iVar8;
        piVar11 = *(int64_t **)0xffffffffc028a748;
        if ((((*(int64_t **)0xffffffffc028a748)[0x19] == 0) || ((*(int64_t **)0xffffffffc028a748)[0x1a] == 0)) ||
           ((*(int64_t **)0xffffffffc028a748)[0x1b] == 0)) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c4c0, "vgvs_init_attr_groups");
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029da28, "vgvs_init_attr_groups");
                }
                goto code_r0xffffffffc0273273;
            }
            goto code_r0xffffffffc0273287;
        }
        iVar8 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc0, 0xdc0, 0x10);
        piVar11[0x1c] = iVar8;
        puVar1 = (undefined8 *)(*(int64_t **)0xffffffffc028a748)[0x1c];
        if (puVar1 == (undefined8 *)0x0) goto code_r0xffffffffc0272d8e;
        uVar9 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0xdc0, 0x28);
        *puVar1 = uVar9;
        iVar8 = *(int64_t *)(*(int64_t **)0xffffffffc028a748)[0x1c];
        if (iVar8 == 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c480, "vgvs_init_attr_groups");
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029db40, "vgvs_init_attr_groups");
                }
code_r0xffffffffc0273273:
                LOCK();
                piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar11 = *piVar11 + 1;
                UNLOCK();
            }
code_r0xffffffffc0273287:
            sym.vgvs_clean_attr_groups();
            uVar10 = 0xfffffff4;
            bVar3 = false;
            goto code_r0xffffffffc0272d96;
        }
        uVar9 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc8, 0xdc0, 0x20);
        piVar11 = *(int64_t **)0xffffffffc028a748;
        *(undefined8 *)(iVar8 + 0x18) = uVar9;
        if (*(int64_t *)(*(int64_t *)piVar11[0x1c] + 0x18) == 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c440, "vgvs_init_attr_groups");
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029db88, "vgvs_init_attr_groups");
                }
                goto code_r0xffffffffc0273273;
            }
            goto code_r0xffffffffc0273287;
        }
        **(int64_t **)0xffffffffc028a720 = piVar11[0x19];
        **(int64_t **)0xffffffffc028a718 = piVar11[0x1a];
        **(int64_t **)0xffffffffc028a710 = piVar11[0x1b];
        **(undefined8 **)(*(int64_t *)piVar11[0x1c] + 0x18) = *(int64_t **)0xffffffffc028a720;
        *(int64_t **)(*(int64_t *)(*(int64_t *)piVar11[0x1c] + 0x18) + 8) = *(int64_t **)0xffffffffc028a718;
        *(int64_t **)(*(int64_t *)(*(int64_t *)piVar11[0x1c] + 0x18) + 0x10) = *(int64_t **)0xffffffffc028a710;
        iVar8 = *(int64_t *)0xffffffffc028a700;
        *(undefined4 *)(piVar11 + 0xe) = 0xff;
        piVar11[0x10] = iVar8;
        *(undefined2 *)(piVar11 + 0x17) = 0x180;
        piVar11[0xf] = *piVar11;
        piVar11[0x16] = piVar11[1];
        uVar6 = func_0xffffffff8182cb30();
        piVar11 = *(int64_t **)0xffffffffc028a748;
        uVar10 = (uint64_t)uVar6;
        if (uVar6 != 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c780, 0xffffffffc0295e98);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029dbd8, 0xffffffffc0295e98, uVar10);
                }
                LOCK();
                piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar11 = *piVar11 + 1;
                UNLOCK();
            }
            bVar3 = false;
            goto code_r0xffffffffc0272d96;
        }
        iVar8 = func_0xffffffff81104170(0xffffffffc02aef98, 0x52, 0);
        piVar11[0xc] = iVar8;
        piVar11 = *(int64_t **)0xffffffffc028a748;
        if ((*(int64_t **)0xffffffffc028a748)[0xc] == 0) {
            bVar3 = true;
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c740, 0xffffffffc0295e98);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029dc18, 0xffffffffc0295e98);
                }
                goto code_r0xffffffffc0272f16;
            }
            goto code_r0xffffffffc0272d96;
        }
        iVar8 = func_0xffffffff81104170(0xffffffffc02aefa7, 0x10, 0);
        piVar11[0xd] = iVar8;
        if ((*(int64_t **)0xffffffffc028a748)[0xd] == 0) {
            bVar3 = true;
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c700, 0xffffffffc0295e98);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029dc50, 0xffffffffc0295e98);
                }
                goto code_r0xffffffffc0272f16;
            }
            goto code_r0xffffffffc0272d96;
        }
        uVar6 = func_0xffffffff8136e9f0
                          (*(int64_t **)0xffffffffc028a748 + 10, 0, 0x100000, **(int64_t **)0xffffffffc028a748);
        piVar11 = *(int64_t **)0xffffffffc028a748;
        uVar10 = (uint64_t)uVar6;
        if (uVar6 != 0) {
            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c6c0, 0xffffffffc0295e98);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029dc90, 0xffffffffc0295e98, uVar10);
                }
                goto code_r0xffffffffc0272f16;
            }
code_r0xffffffffc0272f2a:
            bVar3 = true;
            goto code_r0xffffffffc0272d96;
        }
        iVar8 = func_0xffffffff8183d240(**(int64_t **)0xffffffffc028a748);
        piVar11[0xb] = iVar8;
        piVar11 = *(int64_t **)0xffffffffc028a748;
        uVar6 = *(uint32_t *)0xffffffffc0277788;
        uVar2 = (*(int64_t **)0xffffffffc028a748)[0xb];
        if (0xfffffffffffff000 < uVar2) {
            (*(int64_t **)0xffffffffc028a748)[0xb] = 0;
            uVar10 = uVar2 & 0xffffffff;
            if (((2 < uVar6) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c680, 0xffffffffc0295e98);
                if (iVar7 != 0) {
                    func_0xffffffff811545a0(0xffffffffc029dcd0, 0xffffffffc0295e98, uVar10);
                }
code_r0xffffffffc0272f16:
                LOCK();
                piVar11 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                *piVar11 = *piVar11 + 1;
                UNLOCK();
                goto code_r0xffffffffc0272f2a;
            }
            bVar3 = true;
            bVar5 = true;
            if (piVar11[0x1f] == 0) goto code_r0xffffffffc0272dc3;
            goto code_r0xffffffffc0272da2;
        }
        iVar8 = sym.vduse_global_iovad_create();
        piVar11[0x1f] = iVar8;
        piVar11 = *(int64_t **)0xffffffffc028a748;
        iVar8 = *(int64_t *)0xffffffffc028a728;
        if ((*(int64_t **)0xffffffffc028a748)[0x1f] != 0) {
            *(undefined8 *)(*(int64_t *)0xffffffffc028a728 + 8) = *(undefined8 *)0xffffffffc028a730;
            *(int64_t *)(iVar8 + 0x10) = piVar11[0x20];
            sym.vs_add_gv(3, piVar11);
            return 0;
        }
        bVar3 = true;
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar7 = func_0xffffffff81cf0ab0(0xffffffffc027c640, 0xffffffffc0295e98);
            if (iVar7 != 0) {
                func_0xffffffff811545a0(0xffffffffc029dd10, 0xffffffffc0295e98);
            }
            goto code_r0xffffffffc0272f16;
        }
    }
    piVar11 = *(int64_t **)0xffffffffc028a748;
    if ((*(int64_t **)0xffffffffc028a748)[0xb] != 0) {
        func_0xffffffff8183d740();
        piVar11 = *(int64_t **)0xffffffffc028a748;
    }
code_r0xffffffffc0272dc3:
    if ((int32_t)piVar11[10] == 0) {
        func_0xffffffff8136e500(0, 0x100000);
        piVar11 = *(int64_t **)0xffffffffc028a748;
    }
    if (piVar11[0xd] != 0) {
        func_0xffffffff81103160();
        piVar11 = *(int64_t **)0xffffffffc028a748;
    }
    if (piVar11[0xc] != 0) {
        func_0xffffffff81103160();
    }
    if (bVar3) {
        func_0xffffffff8182cca0(*(int64_t **)0xffffffffc028a748 + 0xe);
    }
    sym.vgvs_clean_attr_groups();
    sym.vgvs_clean_vq_attrs();
    func_0xffffffff812dc810((*(int64_t **)0xffffffffc028a748)[1]);
    func_0xffffffff812dc810(**(int64_t **)0xffffffffc028a748);
    func_0xffffffff812dc810(*(int64_t **)0xffffffffc028a748);
    *(undefined8 *)0xffffffffc028a748 = (int64_t *)0x0;
    return uVar10;
}

// WARNING: [rz-ghidra] Detected overlap for variable var_39h
// WARNING: [rz-ghidra] Detected overlap for variable var_15ch
// WARNING: [rz-ghidra] Detected overlap for variable var_164h
// WARNING: [rz-ghidra] Detected overlap for variable var_174h
// WARNING: [rz-ghidra] Detected overlap for variable var_166h
// WARNING: [rz-ghidra] Detected overlap for variable var_170h
// WARNING: [rz-ghidra] Detected overlap for variable var_13eh
// WARNING: [rz-ghidra] Detected overlap for variable var_178h
// WARNING: [rz-ghidra] Detected overlap for variable var_158h
// WARNING: [rz-ghidra] Detected overlap for variable var_142h
// WARNING: [rz-ghidra] Detected overlap for variable var_140h
// WARNING: [rz-ghidra] Detected overlap for variable var_14ah
// WARNING: [rz-ghidra] Detected overlap for variable var_14ch
// WARNING: [rz-ghidra] Detected overlap for variable var_284h
// WARNING: [rz-ghidra] Detected overlap for variable var_285h
// WARNING: [rz-ghidra] Detected overlap for variable var_168h
// WARNING: [rz-ghidra] Detected overlap for variable var_26ch
// WARNING: [rz-ghidra] Detected overlap for variable var_26eh
// WARNING: [rz-ghidra] Detected overlap for variable var_270h

/* === vduse_ioctl @ entry 0xffffffffc026cab0 body 0xffffffffc026cab6 size 0x17e3 (source key2.txt) === */
int64_t fcn.ffffffffc026cab6
                  (int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg_28h, int64_t arg_30h, int64_t arg_140h)
{
    int32_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    undefined8 *puVar4;
    undefined2 *puVar5;
    uint8_t uVar6;
    char cVar7;
    int32_t iVar8;
    undefined4 uVar9;
    int32_t iVar10;
    int64_t iVar11;
    int64_t *piVar12;
    uint64_t uVar13;
    int64_t iVar14;
    undefined8 uVar15;
    code *pcVar16;
    uint64_t extraout_RDX;
    uint64_t extraout_RDX_00;
    uint64_t extraout_RDX_01;
    uint64_t extraout_RDX_02;
    uint32_t uVar17;
    int64_t iVar18;
    undefined8 *puVar19;
    int64_t *piVar20;
    uint32_t uVar21;
    int64_t iVar22;
    int64_t in_GS_OFFSET;
    bool bVar23;
    undefined auVar24 [16];
    int64_t var_280h;
    int64_t var_278h;
    undefined8 var_270h;
    int64_t var_268h;
    int64_t var_260h;
    int64_t var_258h;
    int64_t var_179h;
    uint64_t var_170h;
    undefined2 var_168h;
    uint8_t var_166h;
    uint32_t var_164h;
    int64_t var_160h;
    undefined8 var_158h;
    undefined2 var_14ch;
    undefined2 var_14ah;
    int64_t var_146h;
    undefined2 var_13eh;
    int64_t var_138h;
    undefined var_39h;
    int64_t var_38h;
    
    piVar3 = *(int64_t **)(arg1 + 200);
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    func_0xffffffff81d0ec10(*(int64_t *)0xffffffffc028a748 + 0x10);
    iVar11 = *(int64_t *)0xffffffffc028a748;
    uVar21 = (uint32_t)arg2;
    if (uVar21 == 0x41028123) {
code_r0xffffffffc026ce6b:
        func_0xffffffff81d0db90(*(int64_t *)0xffffffffc028a748 + 0x10);
        iVar8 = sym.vduse_virtio_ioctl.constprop.0(arg2 & 0xffffffff, arg3);
        iVar18 = (int64_t)iVar8;
        goto code_r0xffffffffc026cb99;
    }
    if (0x41028123 < uVar21) {
        if (uVar21 == 0xc0288126) {
            uVar15 = *(undefined8 *)(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8) + 8);
            if ((char)piVar3[1] == '\0') {
                iVar18 = -0x5f;
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027cfc0, 0xffffffffc0296028);
                    if (iVar8 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029cba8, 0xffffffffc0296028);
                    }
                    LOCK();
                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                    *piVar3 = *piVar3 + 1;
                    UNLOCK();
                    iVar18 = -0x5f;
                }
            } else {
                iVar11 = func_0xffffffff81715de0(&var_278h, arg3, 0x28);
                if (iVar11 == 0) {
                    iVar11 = func_0xffffffff812dc640((var_278h & 0xffffffffU) << 6, 0xdc0);
                    if (iVar11 == 0) {
                        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                            iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027cf80, 0xffffffffc0296028);
                            if (iVar8 != 0) {
                                func_0xffffffff811545a0(0xffffffffc029cc00, 0xffffffffc0296028);
                            }
                            LOCK();
                            piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                            *piVar3 = *piVar3 + 1;
                            UNLOCK();
                        }
                        iVar18 = -0xc;
                    } else {
                        uVar21 = 0;
                        func_0xffffffff81d12830(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8) + 0x18);
                        iVar14 = sym.vhost_iotlb_itree_first(uVar15, 0, 0xffffffffffffffff);
                        iVar18 = 0;
                        if (iVar14 != 0) {
                            do {
                                iVar18 = (int64_t)(int32_t)uVar21;
                                if ((uint32_t)var_278h <= uVar21) goto code_r0xffffffffc026d298;
                                piVar3 = *(int64_t **)(iVar14 + 0x58);
                                piVar12 = (int64_t *)(iVar18 * 0x40 + iVar11);
                                uVar21 = uVar21 + 1;
                                *piVar12 = piVar3[1];
                                piVar12[1] = *(int64_t *)(iVar14 + 0x28);
                                piVar12[2] = *(int64_t *)(iVar14 + 0x30);
                                *(char *)(piVar12 + 3) = (char)*(undefined4 *)(iVar14 + 0x48);
                                *(undefined4 *)(piVar12 + 4) = *(undefined4 *)(*(int64_t *)(*piVar3 + 200) + 0x780);
                                iVar14 = sym.virtio_fs_put_0xffffffffc0274540(iVar14, 0, 0xffffffffffffffff);
                            } while (iVar14 != 0);
                            iVar18 = (int64_t)(int32_t)uVar21;
                        }
code_r0xffffffffc026d298:
                        LOCK();
                        piVar1 = (int32_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8) + 0x18);
                        *piVar1 = *piVar1 + -0x200;
                        UNLOCK();
                        if (0x7fffffff < (uint64_t)(iVar18 << 6)) {
    // WARNING: Does not return
                            pcVar16 = (code *)invalidInstructionException();
                            (*pcVar16)();
                        }
                        iVar14 = func_0xffffffff81715e50(arg3 + 0x28, iVar11);
                        if (iVar14 != 0) {
                            iVar18 = -0xe;
                        }
                        func_0xffffffff812dc810(iVar11);
                    }
                } else {
                    iVar18 = -0xe;
                }
            }
            func_0xffffffff81d0db90(*(int64_t *)0xffffffffc028a748 + 0x10);
            goto code_r0xffffffffc026cb99;
        }
        if (uVar21 < 0xc0288127) {
            if (uVar21 == 0x41408102) {
                iVar18 = -0xe;
                iVar11 = func_0xffffffff81715de0(&var_278h, arg3, 0x140);
                if (iVar11 != 0) goto code_r0xffffffffc026cb89;
                var_179h._0_1_ = 0;
                if (((0x1000 < (uint32_t)var_160h) || (0x1000 < var_160h._4_4_)) ||
                   ((0xffff < var_164h ||
                    (((stack0xfffffffffffffe8c != 0x1a && stack0xfffffffffffffe8c < 0x30) &&
                      *(char *)0xffffffffc028a750 == '\0' && (1 < stack0xfffffffffffffe8c - 1)))))) {
                    if ((2 < *(uint32_t *)0xffffffffc0277788) &&
                       ((*(int64_t *)0xffffffffc028a670 != 0 &&
                        (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)))) {
                        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027d080, 0xffffffffc0296028);
                        if (iVar8 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029c848, 0xffffffffc0296028);
                        }
                        goto code_r0xffffffffc026d066;
                    }
                    goto code_r0xffffffffc026d0ce;
                }
                if ((uint16_t)var_146h == 0) {
                    var_146h._0_2_ = (uint16_t)stack0xfffffffffffffe8c;
                }
                if ((var_166h & 4) == 0) {
                    uVar13 = 0;
                } else {
                    uVar13 = func_0xffffffff812cf680(arg3 + 0x140, var_160h._4_4_);
                    iVar18 = (int64_t)(int32_t)uVar13;
                    if (0xfffffffffffff000 < uVar13) goto code_r0xffffffffc026cb89;
                }
                iVar11 = *piVar3;
                if (*(uint64_t *)0xffffffffc027e0f8 < var_170h) {
                    if (((3 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027ce40, "vduse_create_dev");
                        if (iVar8 != 0) {
                            func_0xffffffff811545a0
                                      (0xffffffffc029c878, "vduse_create_dev", var_170h, *(uint64_t *)0xffffffffc027e0f8
                                      );
                        }
                        LOCK();
                        **(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0xe8) =
                             **(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 1;
                        UNLOCK();
                    }
                    iVar18 = -0x16;
                } else {
                    puVar19 = (undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0x30);
                    for (puVar4 = *(undefined8 **)(*(int64_t *)0xffffffffc028a748 + 0x30); puVar19 != puVar4;
                        puVar4 = (undefined8 *)*puVar4) {
                        iVar8 = func_0xffffffff81cf35b0(puVar4[-0xe], &var_278h);
                        if (iVar8 == 0) {
                            if (puVar4 != (undefined8 *)0x3c8) {
                                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                    iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027ce00, "vduse_create_dev");
                                    if (iVar8 != 0) {
                                        func_0xffffffff811545a0(0xffffffffc029c8d0, "vduse_create_dev", &var_278h);
                                    }
                                    LOCK();
                                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                    *piVar3 = *piVar3 + 1;
                                    UNLOCK();
                                }
                                iVar18 = -0x11;
                                goto code_r0xffffffffc026dedd;
                            }
                            break;
                        }
                    }
                    iVar14 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbf8, 0xdc0, 0x600);
                    if (iVar14 != 0) {
                        func_0xffffffff81147790(iVar14 + 0x360, 0xffffffffc02aecd4, 0xffffffffc028a748);
                        func_0xffffffff81147790(iVar14 + 0x4d8, 0xffffffffc02aecdf, 0xffffffffc028a748);
                        *(undefined4 *)(iVar14 + 0x4c4) = 0;
                        *(int64_t *)(iVar14 + 0x3a8) = iVar14 + 0x3a8;
                        *(int64_t *)(iVar14 + 0x3b0) = iVar14 + 0x3a8;
                        *(int64_t *)(iVar14 + 0x3b8) = iVar14 + 0x3b8;
                        *(int64_t *)(iVar14 + 0x3c0) = iVar14 + 0x3b8;
                        *(undefined8 *)(iVar14 + 0x388) = 0;
                        *(int64_t *)(iVar14 + 0x3f0) = iVar14 + 0x3f0;
                        *(int64_t *)(iVar14 + 0x3f8) = iVar14 + 0x3f0;
                        *(code **)(iVar14 + 0x400) = sym.vduse_dev_irq_inject;
                        *(undefined4 *)(iVar14 + 0x380) = 0;
                        *(undefined4 *)(iVar14 + 0x408) = 0;
                        *(undefined8 *)(iVar14 + 1000) = 0xfffffffe0;
                        func_0xffffffff81137b90(iVar14 + 0x390, 0xffffffffc02aecee, 0xffffffffc028a748);
                        *(undefined8 *)(iVar14 + 0x450) = 0xfffffffe0;
                        *(int64_t *)(iVar14 + 0x458) = iVar14 + 0x458;
                        *(int64_t *)(iVar14 + 0x460) = iVar14 + 0x458;
                        *(code **)(iVar14 + 0x468) = sym._show_0xffffffffc02702e0;
                        func_0xffffffff8118e3e0(iVar14 + 0x470, 0xffffffff81101040, 0x200000, 0, 0);
                        func_0xffffffff811841f0(*(undefined8 *)0xffffffffc0226bd0);
                        *(int64_t *)(iVar14 + 0x410) = iVar11;
                        *(undefined2 *)(iVar14 + 0x4a8) = var_13eh;
                        *(uint64_t *)(iVar14 + 0x4c8) = uVar13;
                        *(uint32_t *)(iVar14 + 0x430) = stack0xfffffffffffffe8c;
                        *(undefined4 *)(iVar14 + 0x434) = var_179h._1_4_;
                        *(uint32_t *)(iVar14 + 0x42c) = var_160h._4_4_;
                        *(undefined8 *)(iVar14 + 0x438) = var_158h;
                        *(undefined *)(iVar14 + 0x4c0) = var_146h._4_1_;
                        *(undefined *)(iVar14 + 0x4c1) = var_146h._6_1_;
                        *(uint8_t *)(iVar14 + 0x420) = *(uint8_t *)(iVar14 + 0x420) & 0xfe | var_166h >> 2 & 1;
                        iVar11 = func_0xffffffff812cf470(&var_278h, 0xcc0);
                        *(int64_t *)(iVar14 + 0x358) = iVar11;
                        if (iVar11 == 0) {
                            iVar18 = -0xc;
                        } else {
                            iVar11 = sym.vduse_domain_create
                                               (*(int64_t *)0xffffffffc027e0f0 + -1, var_170h, var_166h >> 3 & 1, 
                                                var_14ah, var_14ch, var_166h >> 1 & 1);
                            *(int64_t *)(iVar14 + 0x350) = iVar11;
                            if (iVar11 == 0) {
                                iVar18 = -0xc;
                            } else {
                                iVar8 = func_0xffffffff81cdb6f0
                                                  (*(int64_t *)0xffffffffc028a748 + 0x40, 0, 0xfffff, 0xcc0);
                                iVar18 = (int64_t)iVar8;
                                if (-1 < iVar8) {
                                    *(int32_t *)(iVar14 + 0x41c) = iVar8;
                                    iVar11 = iVar14 + 8;
                                    func_0xffffffff818331b0(iVar11);
                                    *(code **)(iVar14 + 0x2b8) = sym._show;
                                    iVar18 = *(int64_t *)0xffffffffc028a748;
                                    *(undefined8 *)(iVar14 + 0x2b0) =
                                         *(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0xe0);
                                    *(undefined8 *)(iVar14 + 0x2a8) = *(undefined8 *)(iVar18 + 0x58);
                                    *(uint32_t *)(iVar14 + 0x28c) =
                                         *(uint32_t *)(iVar18 + 0x50) & 0xfff00000 | *(uint32_t *)(iVar14 + 0x41c);
                                    iVar8 = func_0xffffffff818332c0(iVar11, 0xffffffffc02aecfa, &var_278h);
                                    iVar18 = (int64_t)iVar8;
                                    if (iVar8 == 0) {
                                        iVar2 = iVar14 + 0x2e0;
                                        func_0xffffffff8136e610(iVar2, *(undefined8 *)0xffffffffc028a738);
                                        *(undefined8 *)(iVar14 + 800) = *(undefined8 *)0xffffffffc0226bd0;
                                        iVar8 = func_0xffffffff8136ebd0(iVar2, iVar11);
                                        uVar21 = var_164h;
                                        iVar18 = (int64_t)iVar8;
                                        if (iVar8 == 0) {
                                            uVar6 = var_166h & 1;
                                            *(undefined2 *)(iVar14 + 0x422) = var_168h;
                                            *(uint64_t *)(iVar14 + 0x424) = CONCAT44((uint32_t)var_160h, var_164h);
                                            auVar24 = func_0xffffffff812dc640((uint64_t)var_164h << 3, 0xdc0);
                                            uVar13 = auVar24._8_8_;
                                            iVar18 = auVar24._0_8_;
                                            *(int64_t *)(iVar14 + 0x348) = iVar18;
                                            if (iVar18 == 0) {
                                                iVar8 = -0xc;
                                                if ((2 < *(uint32_t *)0xffffffffc0277788) &&
                                                   (*(int64_t *)0xffffffffc028a670 != 0)) {
                                                    if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0) {
                                                        iVar8 = func_0xffffffff81cf0ab0
                                                                          (0xffffffffc027cb00, 0xffffffffc0295f70);
                                                        uVar13 = extraout_RDX_01;
                                                        if (iVar8 != 0) {
                                                            func_0xffffffff811545a0
                                                                      (0xffffffffc029c9b0, 0xffffffffc0295f70);
                                                            uVar13 = extraout_RDX_02;
                                                        }
                                                        LOCK();
                                                        piVar3 = (int64_t *)
                                                                 (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) +
                                                                 8);
                                                        *piVar3 = *piVar3 + 1;
                                                        UNLOCK();
                                                        iVar8 = -0xc;
                                                        goto code_r0xffffffffc026dce1;
                                                    }
                                                    iVar8 = -0xc;
                                                    goto code_r0xffffffffc026dcf6;
                                                }
                                            } else {
                                                uVar17 = 0;
                                                if (uVar21 == 0) {
code_r0xffffffffc026de34:
                                                    iVar11 = *(int64_t *)0xffffffffc028a748;
                                                    pcVar16 = sym.vduse_fs_timeout_handler;
                                                    if (((uint16_t)var_146h != 0x1a) &&
                                                       (pcVar16 = sym.vduse_blk_timeout_handler, (uint16_t)var_146h != 2
                                                       )) {
                                                        pcVar16 = sym.vduse_default_timeout_handler;
                                                    }
                                                    *(uint32_t *)(iVar14 + 0x4f8) = (uint32_t)(uint16_t)var_146h;
                                                    iVar18 = iVar14 + 0x3c8;
                                                    *(code **)(iVar14 + 0x4b0) = pcVar16;
                                                    iVar2 = *(int64_t *)(iVar11 + 0x30);
                                                    cVar7 = func_0xffffffff81729e20(iVar18, iVar11 + 0x30, iVar2);
                                                    if (cVar7 == '\0') goto code_r0xffffffffc026d8b5;
                                                    *(int64_t *)(iVar2 + 8) = iVar18;
                                                    *(int64_t *)(iVar14 + 0x3c8) = iVar2;
                                                    *(int64_t *)(iVar14 + 0x3d0) = iVar11 + 0x30;
                                                    *(int64_t *)(iVar11 + 0x30) = iVar18;
                                                    iVar18 = 0;
                                                    goto code_r0xffffffffc026cb89;
                                                }
                                                while( true ) {
                                                    iVar22 = (int64_t)(int32_t)uVar17;
                                                    uVar15 = func_0xffffffff812dbff0
                                                                       (*(undefined8 *)0xffffffff8234fbe8, 0xdc0, 0x1e0)
                                                    ;
                                                    *(undefined8 *)(iVar18 + iVar22 * 8) = uVar15;
                                                    iVar18 = *(int64_t *)(iVar14 + 0x348);
                                                    puVar5 = *(undefined2 **)(iVar18 + iVar22 * 8);
                                                    if (puVar5 == (undefined2 *)0x0) break;
                                                    *puVar5 = (int16_t)uVar17;
                                                    *(int64_t *)
                                                     (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) + 0x158) =
                                                         iVar14;
                                                    *(undefined4 *)
                                                     (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) + 0xa8) =
                                                         0xffffffff;
                                                    *(uint8_t *)
                                                     (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) + 0xac) =
                                                         uVar6;
                                                    sym.vringh_set_iotlb
                                                              (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) +
                                                               0xd0, *(undefined8 *)
                                                                      (*(int64_t *)(iVar14 + 0x350) + 0xec8), 
                                                               *(int64_t *)(iVar14 + 0x350) + 0xed0);
                                                    iVar18 = *(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8);
                                                    *(undefined8 *)(iVar18 + 0x148) = 0;
                                                    *(undefined8 *)(iVar18 + 0x140) = 0;
                                                    *(undefined4 *)(iVar18 + 0x150) = 0;
                                                    *(undefined8 *)(iVar18 + 0x138) = 0;
                                                    iVar18 = *(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8);
                                                    *(undefined8 *)(iVar18 + 0x128) = 0;
                                                    *(undefined8 *)(iVar18 + 0x120) = 0;
                                                    *(undefined4 *)(iVar18 + 0x130) = 0;
                                                    *(undefined8 *)(iVar18 + 0x118) = 0;
                                                    *(undefined8 *)
                                                     (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) + 0x48) =
                                                         0xfffffffe0;
                                                    iVar18 = *(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8);
                                                    *(int64_t *)(iVar18 + 0x50) = iVar18 + 0x50;
                                                    *(int64_t *)(iVar18 + 0x58) = iVar18 + 0x50;
                                                    *(code **)(*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) +
                                                              0x60) = sym.vduse_vq_irq_inject_work;
                                                    *(undefined4 *)
                                                     (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) + 4) = 0;
                                                    func_0xffffffff81147ef0
                                                              (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) +
                                                               8, 0xffffffffc02aecfd, 0xffffffffc028a748);
                                                    func_0xffffffff81cdc510
                                                              (*(int64_t *)(*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) +
                                                               0x68, *(undefined8 *)0xffffffffc028a728);
                                                    iVar8 = func_0xffffffff81cdd120
                                                                      (*(int64_t *)
                                                                        (*(int64_t *)(iVar14 + 0x348) + iVar22 * 8) +
                                                                       0x68, iVar11, 0xffffffffc02aed14, uVar17);
                                                    if (iVar8 != 0) {
                                                        if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                                            (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                                            iVar10 = func_0xffffffff81cf0ab0
                                                                               (0xffffffffc027ca80, 0xffffffffc0295f70);
                                                            if (iVar10 != 0) {
                                                                func_0xffffffff811545a0
                                                                          (0xffffffffc029ca10, 0xffffffffc0295f70, iVar8
                                                                          );
                                                            }
                                                            LOCK();
                                                            piVar3 = (int64_t *)
                                                                     (*(int64_t *)
                                                                       (*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                                            *piVar3 = *piVar3 + 1;
                                                            UNLOCK();
                                                        }
                                                        iVar18 = *(int64_t *)(iVar14 + 0x348);
                                                        goto code_r0xffffffffc026dca6;
                                                    }
                                                    uVar17 = uVar17 + 1;
                                                    if (uVar17 == uVar21) goto code_r0xffffffffc026de34;
                                                    iVar18 = *(int64_t *)(iVar14 + 0x348);
                                                }
                                                if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                                    (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                                    iVar8 = func_0xffffffff81cf0ab0
                                                                      (0xffffffffc027cac0, 0xffffffffc0295f70);
                                                    if (iVar8 != 0) {
                                                        func_0xffffffff811545a0(0xffffffffc029c9e0, 0xffffffffc0295f70);
                                                    }
                                                    LOCK();
                                                    piVar3 = (int64_t *)
                                                             (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                                    *piVar3 = *piVar3 + 1;
                                                    UNLOCK();
                                                    iVar18 = *(int64_t *)(iVar14 + 0x348);
                                                }
                                                uVar17 = uVar17 - 1;
                                                iVar8 = -0xc;
code_r0xffffffffc026dca6:
                                                iVar22 = (int64_t)(int32_t)uVar17 << 3;
                                                if (-1 < (int32_t)uVar17) {
                                                    do {
                                                        func_0xffffffff81cdc840(*(int64_t *)(iVar18 + iVar22) + 0x68);
                                                        iVar18 = *(int64_t *)(iVar14 + 0x348);
                                                        bVar23 = iVar22 != 0;
                                                        iVar22 = iVar22 + -8;
                                                    } while (bVar23);
                                                }
                                                func_0xffffffff812dc810();
                                                *(undefined8 *)(iVar14 + 0x348) = 0;
                                                uVar13 = extraout_RDX;
code_r0xffffffffc026dce1:
                                                if ((2 < *(uint32_t *)0xffffffffc0277788) &&
                                                   (*(int64_t *)0xffffffffc028a670 != 0)) {
code_r0xffffffffc026dcf6:
                                                    if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0) {
                                                        iVar10 = func_0xffffffff81cf0ab0
                                                                           (0xffffffffc027cd00, "vduse_create_dev");
                                                        uVar13 = extraout_RDX_00;
                                                        if (iVar10 != 0) {
                                                            uVar13 = (uint64_t)(var_166h & 1);
                                                            func_0xffffffff811545a0
                                                                      (0xffffffffc029ca48, "vduse_create_dev", iVar8, 
                                                                       (uint32_t)var_160h, var_168h, var_164h);
                                                        }
                                                        LOCK();
                                                        piVar3 = (int64_t *)
                                                                 (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) +
                                                                 8);
                                                        *piVar3 = *piVar3 + 1;
                                                        UNLOCK();
                                                    }
                                                }
                                            }
                                            iVar18 = (int64_t)iVar8;
                                            func_0xffffffff8136eb40(iVar2, iVar11, uVar13);
                                        } else if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                                   (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                                  (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                            iVar10 = func_0xffffffff81cf0ab0(0xffffffffc027cd40, "vduse_create_dev");
                                            if (iVar10 != 0) {
                                                func_0xffffffff811545a0
                                                          (0xffffffffc029c978, "vduse_create_dev", iVar8, &var_278h);
                                            }
                                            goto code_r0xffffffffc026d6bd;
                                        }
                                    } else if (((2 < *(uint32_t *)0xffffffffc0277788) &&
                                               (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                              (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                        iVar10 = func_0xffffffff81cf0ab0(0xffffffffc027cd80, "vduse_create_dev");
                                        if (iVar10 != 0) {
                                            func_0xffffffff811545a0
                                                      (0xffffffffc029c940, "vduse_create_dev", &var_278h, iVar8);
                                        }
code_r0xffffffffc026d6bd:
                                        LOCK();
                                        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                        *piVar3 = *piVar3 + 1;
                                        UNLOCK();
                                    }
                                    func_0xffffffff818333a0(iVar11);
                                    goto code_r0xffffffffc026cb89;
                                }
                                sym.vduse_domain_destroy(*(undefined8 *)(iVar14 + 0x350));
                            }
                            func_0xffffffff812dc810(*(undefined8 *)(iVar14 + 0x358));
                        }
                        func_0xffffffff812dc810(*(undefined8 *)(iVar14 + 0x4c8));
                        func_0xffffffff8130dfd0(*(undefined8 *)(iVar14 + 0x4b8));
                        func_0xffffffff812dc810(iVar14);
                        func_0xffffffff81183540(*(undefined8 *)0xffffffffc0226bd0);
                        goto code_r0xffffffffc026cb89;
                    }
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027cdc0, "vduse_create_dev");
                        if (iVar8 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029c910, "vduse_create_dev");
                        }
                        LOCK();
                        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar3 = *piVar3 + 1;
                        UNLOCK();
                    }
                    iVar18 = -0xc;
                }
code_r0xffffffffc026dedd:
                if (uVar13 != 0) {
                    func_0xffffffff812dc810(uVar13);
                }
            } else {
                if (uVar21 != 0xc0288124) goto code_r0xffffffffc026ce2b;
                if ((char)piVar3[1] == '\0') {
                    iVar11 = func_0xffffffff81715de0(&var_278h, arg3, 0x28);
                    if (iVar11 != 0) goto code_r0xffffffffc026d0f4;
                    var_278h = var_278h + 0xfffU & 0xfffffffffffff000;
                    iVar8 = sym.ngh_iov_push_iotlb_0xffffffffc0268320
                                      (*(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0xf8), var_270h & 0xffff, 
                                       var_270h._2_2_, (uint8_t)var_268h & 1, var_278h, (int64_t)&var_270h + 4);
                    iVar18 = (int64_t)iVar8;
                    if (iVar8 == 0) {
                        *(undefined *)(piVar3 + 1) = 1;
                        iVar11 = func_0xffffffff81715e50(arg3, &var_278h, 0x28);
                        if (iVar11 != 0) goto code_r0xffffffffc026d0f4;
code_r0xffffffffc026d8b5:
                        iVar18 = 0;
                    } else if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                              (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar10 = func_0xffffffff81cf0ab0(0xffffffffc027d000, 0xffffffffc0296028);
                        if (iVar10 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029cb68, 0xffffffffc0296028, iVar8);
                        }
                        LOCK();
                        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar3 = *piVar3 + 1;
                        UNLOCK();
                    }
                } else {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027d040, 0xffffffffc0296028);
                        if (iVar8 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029cb20, 0xffffffffc0296028, (char)piVar3[1]);
                        }
                        LOCK();
                        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar3 = *piVar3 + 1;
                        UNLOCK();
                    }
                    iVar18 = -0x11;
                }
            }
        } else {
            if (uVar21 != 0xc0408125) goto code_r0xffffffffc026ce2b;
            if ((char)piVar3[1] == '\0') {
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027cf40, 0xffffffffc0296028);
                    if (iVar8 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029cc38, 0xffffffffc0296028);
                    }
                    LOCK();
                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                    *piVar3 = *piVar3 + 1;
                    UNLOCK();
                }
                iVar18 = -0x5f;
                goto code_r0xffffffffc026cb89;
            }
            iVar11 = func_0xffffffff81715de0(&var_278h, arg3, 0x40);
            if (iVar11 == 0) {
                if ((uint64_t)var_268h < var_270h) {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027cf00, 0xffffffffc0296028);
                        if (iVar8 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029cc88, 0xffffffffc0296028, var_270h, var_268h);
                        }
code_r0xffffffffc026d066:
                        LOCK();
                        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar3 = *piVar3 + 1;
                        UNLOCK();
                    }
                } else {
                    iVar11 = 0;
                    func_0xffffffff81d12830(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8) + 0x18);
                    iVar18 = sym.vhost_iotlb_itree_first
                                       (*(undefined8 *)(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8) + 8), 
                                        var_270h, var_268h);
                    if (iVar18 != 0) {
                        piVar3 = *(int64_t **)(iVar18 + 0x58);
                        iVar11 = *piVar3;
                        LOCK();
                        *(int64_t *)(iVar11 + 0x18) = *(int64_t *)(iVar11 + 0x18) + 1;
                        UNLOCK();
                        var_278h = piVar3[1];
                        var_270h = *(uint64_t *)(iVar18 + 0x28);
                        var_268h = *(int64_t *)(iVar18 + 0x30);
                        var_260h._0_1_ = (undefined)*(undefined4 *)(iVar18 + 0x48);
                        var_258h._0_4_ = *(undefined4 *)(*(int64_t *)(iVar11 + 200) + 0x780);
                    }
                    LOCK();
                    piVar1 = (int32_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8) + 0x18);
                    *piVar1 = *piVar1 + -0x200;
                    UNLOCK();
                    if (iVar11 != 0) {
                        iVar18 = func_0xffffffff81715e50(arg3, &var_278h, 0x40);
                        if (iVar18 == 0) {
                            uVar9 = sym.perm_to_file_flags((undefined)var_260h);
                            iVar8 = func_0xffffffff8138eee0(uVar9);
                            iVar18 = (int64_t)iVar8;
                            if (iVar8 < 0) {
                                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                    iVar10 = func_0xffffffff81cf0ab0(0xffffffffc027ce80, 0xffffffffc0296028);
                                    if (iVar10 != 0) {
                                        func_0xffffffff811545a0(0xffffffffc029cd40, 0xffffffffc0296028, iVar8);
                                    }
                                    LOCK();
                                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                    *piVar3 = *piVar3 + 1;
                                    UNLOCK();
                                }
                                func_0xffffffff8136abd0(iVar11);
                            } else {
                                func_0xffffffff8138ea10(iVar8, iVar11);
                            }
                            goto code_r0xffffffffc026cb89;
                        }
                        func_0xffffffff8136abd0(iVar11);
                        goto code_r0xffffffffc026d0f4;
                    }
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027cec0, 0xffffffffc0296028);
                        if (iVar8 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029cce0, 0xffffffffc0296028, var_270h, var_268h);
                        }
                        goto code_r0xffffffffc026d066;
                    }
                }
code_r0xffffffffc026d0ce:
                iVar18 = -0x16;
            } else {
code_r0xffffffffc026d0f4:
                iVar18 = -0xe;
            }
        }
code_r0xffffffffc026cb89:
        func_0xffffffff81d0db90(*(int64_t *)0xffffffffc028a748 + 0x10);
        goto code_r0xffffffffc026cb99;
    }
    if (uVar21 == 0x8101) {
        if ((uint64_t)arg3 < 0x100) {
            *piVar3 = arg3;
            iVar18 = 0;
            func_0xffffffff81d0db90(iVar11 + 0x10);
            goto code_r0xffffffffc026cb99;
        }
        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc026ce2b;
        iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027d0c0, 0xffffffffc0296028);
        if (iVar8 != 0) {
            func_0xffffffff811545a0(0xffffffffc029c800, 0xffffffffc0296028, arg3);
        }
        LOCK();
        piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
        *piVar3 = *piVar3 + 1;
        UNLOCK();
        func_0xffffffff81d0db90(*(int64_t *)0xffffffffc028a748 + 0x10);
    } else {
        if (uVar21 < 0x8102) {
            if (uVar21 == 0x8100) {
                iVar18 = (int64_t)(int32_t)*piVar3;
                func_0xffffffff81d0db90(*(int64_t *)0xffffffffc028a748 + 0x10);
                goto code_r0xffffffffc026cb99;
            }
        } else {
            if (uVar21 == 0x41008103) {
                iVar18 = -0xe;
                iVar11 = func_0xffffffff81715de0(&var_138h, arg3, 0x100);
                if (iVar11 == 0) {
                    var_39h = 0;
                    piVar12 = (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30);
                    for (piVar3 = *(int64_t **)(*(int64_t *)0xffffffffc028a748 + 0x30); piVar12 != piVar3;
                        piVar3 = (int64_t *)*piVar3) {
                        piVar20 = piVar3 + -0x79;
                        iVar8 = func_0xffffffff81cf35b0(piVar3[-0xe], &var_138h);
                        if (iVar8 == 0) {
                            func_0xffffffff811545a0(0xffffffffc029cab0, &var_138h, piVar20);
                            if (piVar20 == (int64_t *)0x0) goto code_r0xffffffffc026d0ce;
                            piVar12 = piVar3 + -0xd;
                            func_0xffffffff81d0ec10(piVar12);
                            if ((*piVar20 == 0) && ((char)piVar3[10] == '\0')) {
                                *(undefined *)(piVar3 + 10) = 1;
                                *(undefined *)((int64_t)piVar3 + 0x81) = 1;
                                func_0xffffffff81d0db90(piVar12);
                                func_0xffffffff81102a60(piVar3 + 0x11);
                                cVar7 = func_0xffffffff81729ec0(piVar3);
                                if (cVar7 != '\0') {
                                    iVar11 = *piVar3;
                                    piVar12 = (int64_t *)piVar3[1];
                                    *(int64_t **)(iVar11 + 8) = piVar12;
                                    *piVar12 = iVar11;
                                }
                                *piVar3 = -0x2152ffffffffff00;
                                piVar3[1] = -0x2152fffffffffede;
                                func_0xffffffff8136eb40(piVar3 + -0x1d, piVar3 + -0x78);
                                iVar11 = piVar3[-0x10];
                                if (iVar11 != 0) {
                                    uVar21 = 0;
                                    if (*(int32_t *)((int64_t)piVar3 + 0x5c) != 0) {
                                        do {
                                            iVar18 = (int64_t)(int32_t)uVar21;
                                            uVar21 = uVar21 + 1;
                                            *(undefined8 *)(*(int64_t *)(iVar11 + iVar18 * 8) + 0x158) = 0;
                                            func_0xffffffff811014f0(*(int64_t *)(piVar3[-0x10] + iVar18 * 8) + 0x48);
                                            func_0xffffffff81cdc840(*(int64_t *)(piVar3[-0x10] + iVar18 * 8) + 0x68);
                                            iVar11 = piVar3[-0x10];
                                        } while (uVar21 < *(uint32_t *)((int64_t)piVar3 + 0x5c));
                                    }
                                    func_0xffffffff812dc810();
                                }
                                iVar18 = 0;
                                func_0xffffffff818333a0(piVar3 + -0x78);
                            } else {
                                if ((2 < *(uint32_t *)0xffffffffc0277788) &&
                                   ((*(int64_t *)0xffffffffc028a670 != 0 &&
                                    (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)))) {
                                    iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027ca40, "vduse_destroy_dev");
                                    if (iVar8 != 0) {
                                        func_0xffffffff811545a0
                                                  (0xffffffffc029cad8, "vduse_destroy_dev", &var_138h, *piVar20, 
                                                   (char)piVar3[10]);
                                    }
                                    LOCK();
                                    piVar3 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                    *piVar3 = *piVar3 + 1;
                                    UNLOCK();
                                }
                                iVar18 = -0x10;
                                func_0xffffffff81d0db90(piVar12);
                            }
                            goto code_r0xffffffffc026cb89;
                        }
                    }
                    func_0xffffffff811545a0(0xffffffffc029cab0, &var_138h, 0);
                    goto code_r0xffffffffc026d0ce;
                }
                goto code_r0xffffffffc026cb89;
            }
            if (uVar21 + 0xbeff7ee0 < 3) goto code_r0xffffffffc026ce6b;
        }
code_r0xffffffffc026ce2b:
        func_0xffffffff81d0db90(*(int64_t *)0xffffffffc028a748 + 0x10);
    }
    iVar18 = -0x16;
code_r0xffffffffc026cb99:
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return iVar18;
    }
    // WARNING: Does not return
    pcVar16 = (code *)invalidInstructionException();
    (*pcVar16)();
}

// WARNING: [rz-ghidra] Detected overlap for variable var_94h
// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

/* === vduse_dev_ioctl @ entry 0xffffffffc0271100 body 0xffffffffc0271106 size 0xf14 (source key2.txt) === */
int64_t fcn.ffffffffc0271106(int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg_30h)
{
    code *pcVar1;
    int64_t iVar2;
    int32_t iVar3;
    uint32_t uVar4;
    undefined4 uVar5;
    int32_t iVar6;
    int64_t iVar7;
    int64_t iVar8;
    int64_t *piVar9;
    int64_t iVar10;
    int64_t *piVar11;
    int64_t iVar12;
    int64_t iVar13;
    uint64_t uVar14;
    int64_t extraout_RDX;
    uint64_t uVar15;
    int64_t in_GS_OFFSET;
    int64_t var_a8h;
    int64_t var_a0h;
    int64_t var_98h;
    int64_t var_90h;
    int64_t var_88h;
    int64_t var_80h;
    int64_t var_78h;
    int64_t var_70h;
    int64_t var_68h;
    int64_t var_60h;
    int64_t var_58h;
    int64_t var_50h;
    int64_t var_38h;
    
    iVar12 = *(int64_t *)(arg1 + 200);
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    uVar4 = (uint32_t)arg2;
    if (uVar4 == 0x80088111) {
        func_0xffffffff81d001c0();
        iVar8 = (int64_t)(int32_t)arg3;
        goto code_r0xffffffffc0271210;
    }
    if (0x80088111 < uVar4) {
        if (uVar4 == 0xc0308115) {
            piVar9 = &var_98h;
            iVar8 = func_0xffffffff81715de0(piVar9, arg3, 0x30);
            if (iVar8 == 0) {
                if (*(uint32_t *)(iVar12 + 0x424) <= (uint32_t)var_98h) {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dcc0, 0xffffffffc02962d0);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0
                                      (0xffffffffc029d4b0, 0xffffffffc02962d0, var_98h & 0xffffffff, 
                                       *(undefined4 *)(iVar12 + 0x424));
                        }
                        goto code_r0xffffffffc027166b;
                    }
                    goto code_r0xffffffffc027167f;
                }
                iVar12 = *(int64_t *)
                          (*(int64_t *)(iVar12 + 0x348) +
                          (uint64_t)((uint32_t)var_98h & -(uint32_t)((uint32_t)var_98h < *(uint32_t *)(iVar12 + 0x424)))
                          * 8);
                var_80h = *(int64_t *)(iVar12 + 0xc0);
                var_88h = *(int64_t *)(iVar12 + 200);
                var_90h = *(int64_t *)(iVar12 + 0xb8);
                var_98h = CONCAT44(*(undefined4 *)(iVar12 + 0xb0), (uint32_t)var_98h);
                var_78h._0_2_ = *(undefined2 *)(iVar12 + 0xae);
                var_70h._0_1_ = *(undefined *)(iVar12 + 2);
code_r0xffffffffc0271933:
                iVar12 = func_0xffffffff81715e50(arg3, piVar9, 0x30);
                if (iVar12 == 0) {
                    iVar8 = 0;
                    goto code_r0xffffffffc0271210;
                }
            }
            goto code_r0xffffffffc027146e;
        }
        if (uVar4 < 0xc0308116) {
            if (uVar4 == 0xc001811b) {
                iVar12 = func_0xffffffff81715e50(arg3, iVar12 + 0x448, 1);
                iVar8 = -0xe;
                if (iVar12 == 0) {
                    iVar8 = 0;
                }
                goto code_r0xffffffffc0271210;
            }
            if (uVar4 == 0xc0208104) {
                iVar12 = *(int64_t *)(iVar12 + 0x350);
                iVar8 = func_0xffffffff81715de0(&var_98h, arg3, 0x20);
                if (iVar8 != 0) {
code_r0xffffffffc027146e:
                    iVar8 = -0xe;
                    goto code_r0xffffffffc0271210;
                }
                if ((uint64_t)var_88h < (uint64_t)var_90h) {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dd80, 0xffffffffc02962d0);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029d3c0, 0xffffffffc02962d0, var_90h, var_88h);
                        }
                        goto code_r0xffffffffc027166b;
                    }
                } else {
                    iVar8 = iVar12 + 0xed0;
                    func_0xffffffff81d12960(iVar8);
                    iVar7 = 0;
                    iVar12 = sym.vhost_iotlb_itree_first(*(undefined8 *)(iVar12 + 0xec8), var_90h, var_88h);
                    if (iVar12 != 0) {
                        piVar9 = *(int64_t **)(iVar12 + 0x58);
                        iVar7 = *piVar9;
                        LOCK();
                        *(int64_t *)(iVar7 + 0x18) = *(int64_t *)(iVar7 + 0x18) + 1;
                        UNLOCK();
                        var_98h = piVar9[1];
                        var_90h = *(int64_t *)(iVar12 + 0x28);
                        var_88h = *(int64_t *)(iVar12 + 0x30);
                        var_80h = CONCAT71(var_80h._1_7_, (char)*(undefined4 *)(iVar12 + 0x48));
                    }
                    func_0xffffffff81d12a00(iVar8);
                    if (iVar7 != 0) {
                        iVar12 = func_0xffffffff81715e50(arg3, &var_98h, 0x20);
                        if (iVar12 == 0) {
                            uVar5 = sym.perm_to_file_flags(var_80h & 0xff);
                            iVar3 = func_0xffffffff8138eee0(uVar5);
                            if (iVar3 < 0) {
                                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                    iVar6 = func_0xffffffff81cf0ab0(0xffffffffc027dd00, 0xffffffffc02962d0);
                                    if (iVar6 != 0) {
                                        func_0xffffffff811545a0(0xffffffffc029d470, 0xffffffffc02962d0, iVar3);
                                    }
                                    LOCK();
                                    piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                    *piVar9 = *piVar9 + 1;
                                    UNLOCK();
                                }
                                func_0xffffffff8136abd0(iVar7);
                                iVar8 = (int64_t)iVar3;
                            } else {
                                func_0xffffffff8138ea10(iVar3, iVar7);
                                iVar8 = (int64_t)iVar3;
                            }
                            goto code_r0xffffffffc0271210;
                        }
                        func_0xffffffff8136abd0(iVar7);
                        goto code_r0xffffffffc027146e;
                    }
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dd40, 0xffffffffc02962d0);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029d410, 0xffffffffc02962d0, var_90h, var_88h);
                        }
                        goto code_r0xffffffffc027166b;
                    }
                }
                goto code_r0xffffffffc027167f;
            }
        } else if (uVar4 == 0xc030811a) {
            piVar9 = &var_68h;
            iVar12 = *(int64_t *)(iVar12 + 0x350);
            iVar8 = func_0xffffffff81715de0(piVar9, arg3, 0x30);
            if (iVar8 != 0) goto code_r0xffffffffc027146e;
            if ((uint64_t)var_60h < (uint64_t)var_68h) {
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dbc0, 0xffffffffc02962d0);
                    if (iVar3 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029d7a0, 0xffffffffc02962d0, var_68h, var_60h);
                    }
code_r0xffffffffc027166b:
                    LOCK();
                    piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                    *piVar9 = *piVar9 + 1;
                    UNLOCK();
                }
            } else {
                piVar11 = &var_50h;
                do {
                    if ((char)*piVar11 != '\0') {
                        if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc027167f;
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027db80, 0xffffffffc02962d0);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029d7f8, 0xffffffffc02962d0);
                        }
                        goto code_r0xffffffffc027166b;
                    }
                    piVar11 = (int64_t *)((int64_t)piVar11 + 1);
                } while (&var_38h != piVar11);
                func_0xffffffff81d12960(iVar12 + 0xed0);
                iVar8 = sym.vhost_iotlb_itree_first(*(undefined8 *)(iVar12 + 0xec8), var_68h, var_60h);
                if (iVar8 != 0) {
                    var_68h = *(int64_t *)(iVar8 + 0x28);
                    var_60h = *(int64_t *)(iVar8 + 0x30);
                    var_58h = 0;
                    if (((*(int32_t *)(iVar12 + 0xec0) != 0) && (var_68h == 0)) &&
                       (var_60h == *(int64_t *)(iVar12 + 0xea8) + -1)) {
                        var_58h = 1;
                    }
                }
                func_0xffffffff81d12a00(iVar12 + 0xed0);
                if (extraout_RDX != 0) goto code_r0xffffffffc0271933;
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027db40, 0xffffffffc02962d0);
                    if (iVar3 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029d850, 0xffffffffc02962d0, var_68h, var_60h);
                    }
                    goto code_r0xffffffffc027166b;
                }
            }
            goto code_r0xffffffffc027167f;
        }
code_r0xffffffffc0271209:
        iVar8 = -0x203;
        goto code_r0xffffffffc0271210;
    }
    if (uVar4 == 0x40088105) {
        iVar7 = func_0xffffffff81715de0(&var_98h, arg3, 8);
        iVar8 = -0xe;
        if (iVar7 != 0) goto code_r0xffffffffc0271210;
        if ((uint32_t)var_98h < *(uint32_t *)(iVar12 + 0x424)) {
            iVar12 = *(int64_t *)
                      (*(int64_t *)(iVar12 + 0x348) +
                      (uint64_t)((uint32_t)var_98h & -(uint32_t)((uint32_t)var_98h < *(uint32_t *)(iVar12 + 0x424))) * 8
                      );
            if (var_98h < 0) {
                if (var_98h._4_4_ != -1) goto code_r0xffffffffc02714a4;
                uVar15 = 0;
            } else {
                uVar15 = func_0xffffffff813c6860();
                if (0xfffffffffffff000 < uVar15) {
                    if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dac0, 0xffffffffc02962b0);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029d548, 0xffffffffc02962b0, var_98h._4_4_);
                        }
                        LOCK();
                        piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar9 = *piVar9 + 1;
                        UNLOCK();
                    }
                    iVar8 = (int64_t)(int32_t)uVar15;
                    goto code_r0xffffffffc0271210;
                }
            }
            func_0xffffffff81d12960(iVar12 + 4);
            if (*(int64_t *)(iVar12 + 0x30) != 0) {
                func_0xffffffff813c6910();
            }
            *(uint64_t *)(iVar12 + 0x30) = uVar15;
            func_0xffffffff81d12a00(iVar12 + 4);
            iVar8 = 0;
            goto code_r0xffffffffc0271210;
        }
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027db00, 0xffffffffc02962b0);
            if (iVar3 != 0) {
                func_0xffffffff811545a0
                          (0xffffffffc029d500, 0xffffffffc02962b0, var_98h & 0xffffffff, *(undefined4 *)(iVar12 + 0x424)
                          );
            }
            goto code_r0xffffffffc027166b;
        }
    } else {
        if (0x40088105 < uVar4) {
            if (uVar4 != 0x40308118) {
                if (uVar4 == 0x40308119) {
                    iVar7 = func_0xffffffff81715de0(&var_68h, arg3, 0x30);
                    iVar8 = -0xe;
                    if (iVar7 == 0) {
                        piVar9 = &var_50h;
                        do {
                            if ((char)*piVar9 != '\0') {
                                if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0))
                                goto code_r0xffffffffc027167f;
                                iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dc00, 0xffffffffc02962d0);
                                if (iVar3 != 0) {
                                    func_0xffffffff811545a0(0xffffffffc029d748, 0xffffffffc02962d0);
                                }
                                goto code_r0xffffffffc027166b;
                            }
                            piVar9 = (int64_t *)((int64_t)piVar9 + 1);
                        } while (&var_38h != piVar9);
                        iVar3 = sym.vduse_dev_dereg_umem(iVar12, var_60h, var_58h);
                        iVar8 = (int64_t)iVar3;
                    }
                    goto code_r0xffffffffc0271210;
                }
                goto code_r0xffffffffc0271209;
            }
            iVar10 = func_0xffffffff81715de0(&var_68h, arg3, 0x30);
            iVar2 = var_58h;
            iVar13 = var_60h;
            iVar7 = var_68h;
            iVar8 = -0xe;
            if (iVar10 != 0) goto code_r0xffffffffc0271210;
            piVar9 = &var_50h;
            do {
                if ((char)*piVar9 != '\0') {
                    if (((*(uint32_t *)0xffffffffc0277788 < 3) || (*(int64_t *)0xffffffffc028a670 == 0)) ||
                       (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0)) goto code_r0xffffffffc027167f;
                    iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dc40, 0xffffffffc02962d0);
                    if (iVar3 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029d5d0, 0xffffffffc02962d0);
                    }
                    goto code_r0xffffffffc027166b;
                }
                piVar9 = (int64_t *)((int64_t)piVar9 + 1);
            } while (piVar9 != &var_38h);
            if (((*(int32_t *)(*(int64_t *)(iVar12 + 0x350) + 0xec0) == 0) ||
                (var_58h != *(int64_t *)(*(int64_t *)(iVar12 + 0x350) + 0xea8))) ||
               ((var_68h & 0xfffU) != 0 || var_60h != 0)) {
                if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                   (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                    iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027da40, 0xffffffffc0296270);
                    if (iVar3 != 0) {
                        func_0xffffffff811545a0
                                  (0xffffffffc029d628, 0xffffffffc0296270, 
                                   *(undefined4 *)(*(int64_t *)(iVar12 + 0x350) + 0xec0), iVar2, 
                                   *(undefined8 *)(*(int64_t *)(iVar12 + 0x350) + 0xea8), iVar13, iVar7);
                    }
                    goto code_r0xffffffffc027166b;
                }
                goto code_r0xffffffffc027167f;
            }
            func_0xffffffff81d0ec10(iVar12 + 0x4d8);
            if (*(int64_t *)(iVar12 + 0x4d0) == 0) {
                uVar15 = (uint64_t)iVar2 >> 0xc;
                iVar13 = func_0xffffffff8130eba0(uVar15 * 8, 0x400cc0);
                var_a8h = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0xdc0, 0x40);
                if ((iVar13 == 0) || ((undefined8 *)var_a8h == (undefined8 *)0x0)) {
                    if ((2 < *(uint32_t *)0xffffffffc0277788) &&
                       ((*(int64_t *)0xffffffffc028a670 != 0 &&
                        (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)))) {
                        iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027da00, 0xffffffffc0296270);
                        if (iVar3 != 0) {
                            func_0xffffffff811545a0(0xffffffffc029d690, 0xffffffffc0296270);
                        }
                        LOCK();
                        piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                        *piVar9 = *piVar9 + 1;
                        UNLOCK();
                    }
                    iVar8 = -0xc;
                    goto code_r0xffffffffc02718ac;
                }
                func_0xffffffff81d0fd60(*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
                iVar8 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                iVar3 = -0xc;
                if (*(int64_t *)(*(int64_t *)(iVar8 + 0x4a8) + 0x110) + uVar15 <=
                    *(uint64_t *)(*(int64_t *)(iVar8 + 0x7b0) + 0x328) >> 0xc) {
                    uVar14 = func_0xffffffff812eb0c0(iVar7, uVar15, 0x101, iVar13);
                    if (uVar15 == uVar14) {
                        iVar3 = sym.vduse_domain_add_user_bounce_pages
                                          (*(undefined8 *)(iVar12 + 0x350), iVar13, uVar14 & 0xffffffff);
                        if (iVar3 != 0) {
                            if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                               (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                                iVar6 = func_0xffffffff81cf0ab0(0xffffffffc027d980, 0xffffffffc0296270);
                                if (iVar6 != 0) {
                                    func_0xffffffff811545a0(0xffffffffc029d700, 0xffffffffc0296270, iVar3);
                                }
                                LOCK();
                                piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                                *piVar9 = *piVar9 + 1;
                                UNLOCK();
                            }
                            goto code_r0xffffffffc0271c36;
                        }
                        LOCK();
                        piVar9 = (int64_t *)(*(int64_t *)(iVar8 + 0x4a8) + 0x110);
                        *piVar9 = *piVar9 + uVar15;
                        UNLOCK();
                        *(int64_t *)(var_a8h + 0x10) = iVar13;
                        *(uint64_t *)(var_a8h + 8) = uVar15;
                        *(undefined8 *)var_a8h = 0;
                        *(undefined8 *)(var_a8h + 0x18) = *(undefined8 *)(iVar8 + 0x4a8);
                        LOCK();
                        **(int32_t **)(iVar8 + 0x4a8) = **(int32_t **)(iVar8 + 0x4a8) + 1;
                        UNLOCK();
                        *(int64_t *)(iVar12 + 0x4d0) = var_a8h;
                    } else {
                        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
                           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
                            iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027d9c0, 0xffffffffc0296270);
                            if (iVar3 != 0) {
                                func_0xffffffff811545a0(0xffffffffc029d6c0, 0xffffffffc0296270, uVar14, uVar15);
                            }
                            LOCK();
                            piVar9 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
                            *piVar9 = *piVar9 + 1;
                            UNLOCK();
                        }
                        iVar3 = -0xc;
                        if ((int64_t)uVar14 < 0) {
                            iVar3 = (int32_t)uVar14;
                        } else {
code_r0xffffffffc0271c36:
                            if (0 < (int64_t)uVar14) {
                                func_0xffffffff812e7150(iVar13, uVar14);
                            }
                        }
                    }
                }
                func_0xffffffff81148400(*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
                iVar8 = 0;
                if (iVar3 != 0) {
                    iVar8 = (int64_t)iVar3;
                    goto code_r0xffffffffc02718ac;
                }
            } else {
                var_a8h = 0;
                iVar8 = -0x11;
                iVar13 = 0;
code_r0xffffffffc02718ac:
                func_0xffffffff8130dfd0(iVar13);
                func_0xffffffff812dc810(var_a8h);
            }
            func_0xffffffff81d0db90(iVar12 + 0x4d8);
            goto code_r0xffffffffc0271210;
        }
        if (uVar4 == 0x8107) {
            if ((*(uint8_t *)(iVar12 + 0x420) & 1) == 0) {
                func_0xffffffff81d12960(iVar12 + 0x4c4);
                func_0xffffffff812dc810(*(undefined8 *)(iVar12 + 0x4c8));
                *(undefined8 *)(iVar12 + 0x4c8) = 0;
                func_0xffffffff81d12a00(iVar12 + 0x4c4);
            }
            func_0xffffffff81100e20(0xf0, *(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0x60), iVar12 + 1000);
code_r0xffffffffc02714a4:
            iVar8 = 0;
            goto code_r0xffffffffc0271210;
        }
        if (uVar4 != 0x40048106) goto code_r0xffffffffc0271209;
        iVar7 = func_0xffffffff81715de0(&var_98h, arg3, 4);
        iVar8 = -0xe;
        if (iVar7 != 0) goto code_r0xffffffffc0271210;
        if ((uint32_t)var_98h < *(uint32_t *)(iVar12 + 0x424)) {
            uVar4 = (uint32_t)var_98h & -(uint32_t)((uint32_t)var_98h < *(uint32_t *)(iVar12 + 0x424));
            var_98h = CONCAT44(var_98h._4_4_, uVar4);
            iVar12 = *(int64_t *)(*(int64_t *)(iVar12 + 0x348) + (uint64_t)uVar4 * 8);
            if (*(char *)(iVar12 + 0xac) == '\0') {
                sym.vduse_vq_irq_inject();
                iVar8 = 0;
            } else if (*(int32_t *)(iVar12 + 0xa8) == -1) {
                func_0xffffffff81100e20(0xf0, *(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0x60), iVar12 + 0x48);
                iVar8 = 0;
            } else {
                func_0xffffffff81100e20
                          (*(int32_t *)(iVar12 + 0xa8), *(undefined8 *)(*(int64_t *)0xffffffffc028a748 + 0x68), 
                           iVar12 + 0x48);
                iVar8 = 0;
            }
            goto code_r0xffffffffc0271210;
        }
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar3 = func_0xffffffff81cf0ab0(0xffffffffc027dc80, 0xffffffffc02962d0);
            if (iVar3 != 0) {
                func_0xffffffff811545a0
                          (0xffffffffc029d580, 0xffffffffc02962d0, var_98h & 0xffffffff, *(undefined4 *)(iVar12 + 0x424)
                          );
            }
            goto code_r0xffffffffc027166b;
        }
    }
code_r0xffffffffc027167f:
    iVar8 = -0x16;
code_r0xffffffffc0271210:
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return iVar8;
    }
    // WARNING: Does not return
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
}

/* === vduse_dev_write_iter @ entry 0xffffffffc026e5d0 body 0xffffffffc026e5d6 size 0x255 (source key_iface.txt) === */
undefined8 fcn.ffffffffc026e5d6(int64_t arg1, int64_t arg2)
{
    int64_t iVar1;
    int64_t *piVar2;
    code *pcVar3;
    char cVar4;
    int32_t iVar5;
    int64_t iVar6;
    uint64_t uVar7;
    undefined8 extraout_RDX;
    undefined8 uVar8;
    undefined8 *puVar9;
    int64_t *piVar10;
    undefined8 *puVar11;
    int64_t in_GS_OFFSET;
    uint8_t uVar12;
    int64_t var_238h;
    int64_t var_30h;
    int64_t var_28h;
    
    uVar12 = 0;
    var_28h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    iVar1 = *(int64_t *)(*(int64_t *)arg1 + 200);
    iVar6 = func_0xffffffff8170fbe0(&var_238h, 0x210, arg2);
    if (iVar6 == 0x210) {
        func_0xffffffff81d12960(iVar1 + 0x380);
        piVar10 = *(int64_t **)(iVar1 + 0x3b8);
        if ((int64_t *)(iVar1 + 0x3b8) != piVar10) {
code_r0xffffffffc026e664:
            if ((int32_t)var_238h != *(int32_t *)((int64_t)piVar10 + -0x41c)) goto code_r0xffffffffc026e64d;
            cVar4 = func_0xffffffff81729ec0();
            if (cVar4 != '\0') {
                iVar6 = *piVar10;
                piVar2 = (int64_t *)piVar10[1];
                *(int64_t **)(iVar6 + 8) = piVar2;
                *piVar2 = iVar6;
            }
            *piVar10 = -0x2152ffffffffff00;
            piVar10[1] = -0x2152fffffffffede;
            if (piVar10 != (int64_t *)0x420) {
                piVar10[-0x42] = CONCAT44(var_238h._4_4_, (int32_t)var_238h);
                iVar6 = (int64_t)piVar10 + (-0x210 - (int64_t)((uint64_t)(piVar10 + -0x41) & 0xfffffffffffffff8));
                piVar10[-1] = var_30h;
                puVar9 = (undefined8 *)((int64_t)&var_238h - iVar6);
                puVar11 = (undefined8 *)((uint64_t)(piVar10 + -0x41) & 0xfffffffffffffff8);
                for (uVar7 = (uint64_t)((int32_t)iVar6 + 0x210U >> 3); uVar7 != 0; uVar7 = uVar7 - 1) {
                    *puVar11 = *puVar9;
                    puVar9 = puVar9 + (uint64_t)uVar12 * -2 + 1;
                    puVar11 = puVar11 + (uint64_t)uVar12 * -2 + 1;
                }
                *(undefined *)(piVar10 + 5) = 1;
                func_0xffffffff8113a830(piVar10 + 2, 3, 1);
                goto code_r0xffffffffc026e70f;
            }
        }
code_r0xffffffffc026e73f:
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar5 = func_0xffffffff81cf0ab0(0xffffffffc027d900, 0xffffffffc0296250);
            if (iVar5 != 0) {
                func_0xffffffff811545a0(0xffffffffc029ce48, 0xffffffffc0296250);
            }
            LOCK();
            piVar10 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar10 = *piVar10 + 1;
            UNLOCK();
        }
code_r0xffffffffc026e70f:
        func_0xffffffff81d12a00(iVar1 + 0x380);
        uVar8 = extraout_RDX;
    } else {
        if (((2 < *(uint32_t *)0xffffffffc0277788) && (*(int64_t *)0xffffffffc028a670 != 0)) &&
           (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) != 0)) {
            iVar5 = func_0xffffffff81cf0ab0(0xffffffffc027d940, 0xffffffffc0296250);
            if (iVar5 != 0) {
                func_0xffffffff811545a0(0xffffffffc029ce10, 0xffffffffc0296250, iVar6, 0x210);
            }
            LOCK();
            piVar10 = (int64_t *)(*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 8);
            *piVar10 = *piVar10 + 1;
            UNLOCK();
        }
        uVar8 = 0xffffffffffffffea;
    }
    if (var_28h != *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
    // WARNING: Does not return
        pcVar3 = (code *)invalidInstructionException();
        (*pcVar3)();
    }
    return uVar8;
code_r0xffffffffc026e64d:
    piVar10 = (int64_t *)*piVar10;
    if ((int64_t *)(iVar1 + 0x3b8) == piVar10) goto code_r0xffffffffc026e73f;
    goto code_r0xffffffffc026e664;
}

/* === vduse_upgrade @ entry 0xffffffffc0273640 body 0xffffffffc0273646 size 0x258 (source key2.txt) === */
undefined8 fcn.ffffffffc0273646(int64_t arg1, int64_t arg_8h)
{
    int64_t *piVar1;
    uint64_t uVar2;
    uint64_t uVar3;
    int64_t iVar4;
    uint8_t uVar5;
    char cVar6;
    uint32_t uVar7;
    int32_t iVar8;
    int64_t iVar9;
    undefined8 uVar10;
    int64_t iVar11;
    
    iVar9 = sym.plit_0xffffffffc0240800(3);
    uVar7 = *(uint32_t *)(arg1 + 0x10);
    *(int64_t *)0xffffffffc028a748 = iVar9;
    if (uVar7 < 0x75b5) {
        uVar10 = sym.vduse_global_iovad_create();
        *(undefined8 *)(iVar9 + 0xf8) = uVar10;
        iVar9 = *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8);
        if (iVar9 == 0) {
            return 0xfffffff4;
        }
        uVar7 = *(uint32_t *)(arg1 + 0x10);
    } else {
        iVar9 = *(int64_t *)(iVar9 + 0xf8);
    }
    if (uVar7 < 0x75d6) {
        piVar1 = *(int64_t **)(*(int64_t *)0xffffffffc028a748 + 0x30);
        if (piVar1 != (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30)) {
            do {
                iVar4 = piVar1[-0xf];
                iVar11 = sym.hpvs_iova_domain_alloc(2, iVar4);
                *(int64_t *)(iVar4 + 0xef8) = iVar11;
                if (iVar11 == 0) {
                    if (*(uint32_t *)0xffffffffc0277788 < 4) {
                        return 0xfffffff4;
                    }
                    if (*(int64_t *)0xffffffffc028a670 == 0) {
                        return 0xfffffff4;
                    }
                    if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0) {
                        return 0xfffffff4;
                    }
                    iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027c400, 0xffffffffc0295e20);
                    goto joined_r0xffffffffc0273885;
                }
                *(undefined *)(iVar4 + 0x711) = 1;
                uVar5 = 0;
                for (uVar2 = *(uint64_t *)(iVar4 + 0x20); (uVar2 & 1) == 0; uVar2 = uVar2 >> 1 | 0x8000000000000000) {
                    uVar5 = uVar5 + 1;
                }
                *(undefined *)(iVar4 + 0xe61) = 1;
                *(uint64_t *)(iVar4 + 0x718) = *(int64_t *)(iVar4 + 0xea8) - 1U >> (uVar5 & 0x3f);
                uVar5 = 0;
                for (uVar2 = *(uint64_t *)(iVar4 + 0x770); (uVar2 & 1) == 0; uVar2 = uVar2 >> 1 | 0x8000000000000000) {
                    uVar5 = uVar5 + 1;
                }
                *(uint64_t *)(iVar4 + 0xe68) = *(int64_t *)0xffffffffc027e0f0 - 1U >> (uVar5 & 0x3f);
                piVar1 = (int64_t *)*piVar1;
            } while (piVar1 != (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30));
        }
        cVar6 = sym.vduse_giovad_empty(iVar9);
        if (cVar6 == '\0') {
            for (iVar9 = sym.vhost_iotlb_itree_first(*(undefined8 *)(iVar9 + 8), 0, 0xffffffffffffffff); iVar9 != 0;
                iVar9 = sym.virtio_fs_put_0xffffffffc0274540(iVar9, 0, 0xffffffffffffffff)) {
                iVar4 = *(int64_t *)(**(int64_t **)(iVar9 + 0x58) + 200);
                iVar11 = sym.hpvs_iova_domain_alloc(1, iVar4);
                *(int64_t *)(iVar4 + 0x788) = iVar11;
                if (iVar11 == 0) {
                    if (*(uint32_t *)0xffffffffc0277788 < 4) {
                        return 0xfffffff4;
                    }
                    if (*(int64_t *)0xffffffffc028a670 == 0) {
                        return 0xfffffff4;
                    }
                    if (*(int64_t *)(*(int64_t *)0xffffffffc028a670 + 0xe8) == 0) {
                        return 0xfffffff4;
                    }
                    iVar8 = func_0xffffffff81cf0ab0(0xffffffffc027c3c0, 0xffffffffc0295e20);
joined_r0xffffffffc0273885:
                    if (iVar8 != 0) {
                        func_0xffffffff811545a0(0xffffffffc029dd48, 0xffffffffc0295e20);
                    }
                    LOCK();
                    **(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0xe8) =
                         **(int64_t **)(*(int64_t *)0xffffffffc028a670 + 0xe8) + 1;
                    UNLOCK();
                    return 0xfffffff4;
                }
                uVar2 = *(uint64_t *)(iVar9 + 0x30);
                *(undefined *)(iVar4 + 0x711) = 1;
                uVar5 = 0;
                for (uVar3 = *(uint64_t *)(iVar4 + 0x20); (uVar3 & 1) == 0; uVar3 = uVar3 >> 1 | 0x8000000000000000) {
                    uVar5 = uVar5 + 1;
                }
                *(uint64_t *)(iVar4 + 0x718) = uVar2 >> (uVar5 & 0x3f);
            }
        }
    }
    return 0;
}

/* === vduse_degrade @ entry 0xffffffffc02738a0 body 0xffffffffc02738a6 size 0x19d (source key2.txt) === */
void fcn.ffffffffc02738a6(undefined8 placeholder_0, int64_t arg2, int64_t arg_10h)
{
    int64_t *piVar1;
    int64_t iVar2;
    char cVar3;
    int64_t iVar4;
    int64_t iVar5;
    uint32_t uVar6;
    
    uVar6 = *(uint32_t *)(arg2 + 0x10);
    if (uVar6 < 0x75d6) {
        piVar1 = *(int64_t **)(*(int64_t *)0xffffffffc028a748 + 0x30);
        iVar4 = *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0xf8);
        if (piVar1 != (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30)) {
            do {
                iVar5 = piVar1[-0xf];
                func_0xffffffff812dc810(*(undefined8 *)(iVar5 + 0xef8));
                iVar2 = *(int64_t *)0xffffffffc028a748;
                *(undefined8 *)(iVar5 + 0xef8) = 0;
                piVar1 = (int64_t *)*piVar1;
            } while (piVar1 != (int64_t *)(iVar2 + 0x30));
        }
        cVar3 = sym.vduse_giovad_empty(iVar4);
        if (cVar3 == '\0') {
            for (iVar4 = sym.vhost_iotlb_itree_first(*(undefined8 *)(iVar4 + 8), 0, 0xffffffffffffffff); iVar4 != 0;
                iVar4 = sym.virtio_fs_put_0xffffffffc0274540(iVar4, 0, 0xffffffffffffffff)) {
                iVar5 = *(int64_t *)(**(int64_t **)(iVar4 + 0x58) + 200);
                func_0xffffffff812dc810(*(undefined8 *)(iVar5 + 0x788));
                *(undefined8 *)(iVar5 + 0x788) = 0;
            }
        }
        uVar6 = *(uint32_t *)(arg2 + 0x10);
        iVar4 = *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30) + -0x3c8;
        iVar5 = *(int64_t *)0xffffffffc028a748;
        if (*(int64_t *)0xffffffffc028a748 + 0x30 == *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30))
        goto code_r0xffffffffc0273996;
    } else {
        iVar4 = *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30) + -0x3c8;
        iVar5 = *(int64_t *)0xffffffffc028a748;
        if (*(int64_t *)0xffffffffc028a748 + 0x30 == *(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30)) {
            *(undefined8 *)0xffffffffc028a748 = 0;
            return;
        }
    }
    do {
        if (uVar6 < 0x75ad) {
            sym.iova_zone_degrade_030124(*(undefined8 *)(iVar4 + 0x350));
            sym.iova_zone_degrade_030124(*(int64_t *)(iVar4 + 0x350) + 0x750);
            uVar6 = *(uint32_t *)(arg2 + 0x10);
            iVar5 = *(int64_t *)0xffffffffc028a748;
        }
        piVar1 = (int64_t *)(iVar4 + 0x3c8);
        iVar4 = *piVar1 + -0x3c8;
    } while (*piVar1 != iVar5 + 0x30);
code_r0xffffffffc0273996:
    if (uVar6 < 0x75b5) {
        sym.vduse_global_iovad_destroy(*(undefined8 *)(iVar5 + 0xf8));
    }
    *(undefined8 *)0xffffffffc028a748 = 0;
    return;
}

/* === vduse_stage2 @ entry 0xffffffffc0273a40 body 0xffffffffc0273a46 size 0x2b7 (source key2.txt) === */
void fcn.ffffffffc0273a46(void)
{
    int64_t *piVar1;
    char cVar2;
    uint32_t uVar3;
    code *pcVar4;
    int64_t iVar5;
    int64_t *piVar6;
    int64_t *piVar7;
    
    iVar5 = *(int64_t *)0xffffffffc028a748;
    *(code **)(*(int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x58) + 0x20) = sym.vduse_devnode;
    *(code **)(**(int64_t **)(iVar5 + 0xc0) + 0x10) = sym.irq_affinity_show;
    *(code **)(**(int64_t **)(iVar5 + 0xc0) + 0x18) = sym.irq_affinity_store;
    *(code **)(*(int64_t *)(*(int64_t *)(iVar5 + 0xc0) + 8) + 0x18) = sym.vq_attrs_0xffffffffc026b0f0;
    *(code **)(*(int64_t *)(*(int64_t *)(iVar5 + 0xc0) + 0x10) + 0x18) = sym._show_0xffffffffc026e330;
    *(code **)(*(int64_t *)(*(int64_t *)(iVar5 + 0xc0) + 0x18) + 0x10) = sym.irq_use_wq_show;
    *(code **)(*(int64_t *)(*(int64_t *)(iVar5 + 0xc0) + 0x18) + 0x18) = sym.dler_0xffffffffc026bd20;
    if ((*(int64_t *)(iVar5 + 0xf0) == 0) || (*(int64_t *)(iVar5 + 0xe8) == 0)) {
        *(int64_t *)(iVar5 + 0xe8) = iVar5 + 0xe8;
        *(int64_t *)(iVar5 + 0xf0) = iVar5 + 0xe8;
    }
    piVar1 = *(int64_t **)(iVar5 + 0x30);
    if (piVar1 != (int64_t *)(iVar5 + 0x30)) {
        do {
            piVar7 = piVar1 + -0x79;
            if (*piVar7 != 0) {
                *(code **)(*piVar7 + 0x2c0) = sym.vduse_virtio_release_dev;
                piVar6 = *(int64_t **)(*piVar7 + 0x308);
                if (piVar6 != (int64_t *)(*piVar7 + 0x308)) {
                    do {
                        sym.rade(piVar6, sym.vduse_virtio_notify);
                        piVar6 = (int64_t *)*piVar6;
                    } while (piVar6 != (int64_t *)(*piVar7 + 0x308));
                }
            }
            pcVar4 = sym.vduse_fs_timeout_handler;
            if (((int32_t)piVar1[0x26] != 0x1a) && (pcVar4 = sym.vduse_blk_timeout_handler, (int32_t)piVar1[0x26] != 2))
            {
                pcVar4 = sym.vduse_default_timeout_handler;
            }
            piVar1[0x1d] = (int64_t)pcVar4;
            if (piVar1[2] != 0) {
                piVar1[2] = (int64_t)sym.vduse_virtio_config_cb;
            }
            piVar1[-0x22] = (int64_t)sym._show;
            piVar1[0x14] = (int64_t)sym._show_0xffffffffc02702e0;
            piVar1[7] = (int64_t)sym.vduse_dev_irq_inject;
            if (*(int32_t *)((int64_t)piVar1 + 0x5c) != 0) {
                uVar3 = 0;
                do {
                    iVar5 = *(int64_t *)(piVar1[-0x10] + (uint64_t)uVar3 * 8);
                    *(code **)(iVar5 + 0x60) = sym.vduse_vq_irq_inject_work;
                    if (*(int64_t *)(iVar5 + 0x38) != 0) {
                        *(code **)(iVar5 + 0x38) = sym.vduse_virtio_virtqueue_cb;
                    }
                    uVar3 = uVar3 + 1;
                } while (uVar3 < *(uint32_t *)((int64_t)piVar1 + 0x5c));
            }
            sym.hpvs_iova_domain_stage2(*(undefined8 *)(piVar1[-0xf] + 0xef8));
            piVar1 = (int64_t *)*piVar1;
            iVar5 = *(int64_t *)0xffffffffc028a748;
        } while (piVar1 != (int64_t *)(*(int64_t *)0xffffffffc028a748 + 0x30));
    }
    iVar5 = *(int64_t *)(iVar5 + 0xf8);
    cVar2 = sym.vduse_giovad_empty(iVar5);
    if ((cVar2 == '\0') &&
       (iVar5 = sym.vhost_iotlb_itree_first(*(undefined8 *)(iVar5 + 8), 0, 0xffffffffffffffff), iVar5 != 0)) {
        do {
            sym.hpvs_iova_domain_stage2(*(undefined8 *)(*(int64_t *)(**(int64_t **)(iVar5 + 0x58) + 200) + 0x788));
            iVar5 = sym.virtio_fs_put_0xffffffffc0274540(iVar5, 0, 0xffffffffffffffff);
        } while (iVar5 != 0);
        return;
    }
    return;
}

/* === vduse_cleanup @ entry 0xffffffffc0273560 body 0xffffffffc0273566 size 0xb8 (source key2.txt) === */
void fcn.ffffffffc0273566(void)
{
    sym.vs_clean_gv(3);
    sym.vduse_global_iovad_destroy((*(undefined8 **)0xffffffffc028a748)[0x1f]);
    func_0xffffffff8183d740((*(undefined8 **)0xffffffffc028a748)[0xb]);
    func_0xffffffff8136e500(*(undefined4 *)(*(undefined8 **)0xffffffffc028a748 + 10), 0x100000);
    func_0xffffffff81103160((*(undefined8 **)0xffffffffc028a748)[0xd]);
    func_0xffffffff81103160((*(undefined8 **)0xffffffffc028a748)[0xc]);
    func_0xffffffff8182cca0(*(undefined8 **)0xffffffffc028a748 + 0xe);
    sym.vgvs_clean_attr_groups();
    sym.vgvs_clean_vq_attrs();
    func_0xffffffff812dc810((*(undefined8 **)0xffffffffc028a748)[1]);
    func_0xffffffff812dc810(**(undefined8 **)0xffffffffc028a748);
    func_0xffffffff812dc810(*(undefined8 **)0xffffffffc028a748);
    *(undefined8 *)0xffffffffc028a748 = (undefined8 *)0x0;
    return;
}

// WARNING: [rz-ghidra] Detected overlap for variable arg_5ch

/* === virtio_fs_upgrade_start @ entry 0xffffffffc0263b50 body 0xffffffffc0263b56 size 0xa3 (source key2.txt) === */
undefined8 fcn.ffffffffc0263b56(int64_t arg_8h, int64_t arg_20h)
{
    uint16_t uVar1;
    uint16_t uVar2;
    int64_t *piVar3;
    undefined8 uVar4;
    int64_t iVar5;
    
    piVar3 = *(int64_t **)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
    if ((int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28) == piVar3) {
        return 0;
    }
    while( true ) {
        uVar1 = *(uint16_t *)((int64_t)piVar3 + 0x2e);
        uVar2 = *(uint16_t *)((int64_t)piVar3 + 0x2c);
        if (uVar2 < uVar1) {
            iVar5 = (uint64_t)uVar2 * 0x140;
            do {
                uVar4 = sym.fsvq_flush_done_work(piVar3[3] + iVar5, 0);
                if ((int32_t)uVar4 != 0) {
                    return uVar4;
                }
                iVar5 = iVar5 + 0x140;
            } while (((uint64_t)uVar2 + 1 + (uint64_t)((uVar1 - 1) - (uint32_t)uVar2 & 0xffff)) * 0x140 != iVar5);
        }
        uVar4 = func_0xffffffffc02190e0();
        if ((int32_t)uVar4 != 0) break;
        piVar3 = (int64_t *)*piVar3;
        if (piVar3 == (int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28)) {
            return 0;
        }
    }
    return uVar4;
}

// WARNING: [rz-ghidra] Removing arg arg_36h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_34h because it doesn't fit into ProtoModel

/* === virtio_fs_upgrade_end @ entry 0xffffffffc0263c00 body 0xffffffffc0263c06 size 0x8d (source key2.txt) === */
void fcn.ffffffffc0263c06(int64_t arg_8h, int64_t arg_20h)
{
    uint16_t uVar1;
    uint16_t uVar2;
    int64_t *piVar3;
    int32_t iVar4;
    int64_t iVar5;
    int64_t iVar6;
    
    piVar3 = *(int64_t **)(*(int64_t *)0xffffffffc028a6b0 + 0x28);
    iVar5 = *(int64_t *)0xffffffffc028a6b0;
    if ((int64_t *)(*(int64_t *)0xffffffffc028a6b0 + 0x28) == piVar3) {
        return;
    }
    do {
        uVar1 = *(uint16_t *)((int64_t)piVar3 + 0x2e);
        uVar2 = *(uint16_t *)((int64_t)piVar3 + 0x2c);
        if (uVar2 < uVar1) {
            iVar6 = (uint64_t)uVar2 * 0x140;
            do {
                iVar4 = sym.d_req_0xffffffffc02648f0(piVar3[3] + iVar6, 0);
                iVar5 = *(int64_t *)0xffffffffc028a6b0;
                if (iVar4 != 0) break;
                iVar6 = iVar6 + 0x140;
            } while (((uint64_t)uVar2 + 1 + (uint64_t)((uVar1 - 1) - (uint32_t)uVar2 & 0xffff)) * 0x140 != iVar6);
        }
        piVar3 = (int64_t *)*piVar3;
        if (piVar3 == (int64_t *)(iVar5 + 0x28)) {
            return;
        }
    } while( true );
}

// WARNING: [rz-ghidra] Removing arg arg_788h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_711h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Removing arg arg_718h because it doesn't fit into ProtoModel
