// elkeid module anti_rootkit_worker
// VA=0xffffffffc02cb450 body=0xffffffffc02cb456 size=1659 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Variable defined which should be unmapped: var_20h
// WARNING: [rz-ghidra] Detected overlap for variable arg_1ch
// WARNING: [rz-ghidra] Removing arg arg_1a8bbh because it doesn't fit into ProtoModel

undefined8 fcn.ffffffffc02cb456(int64_t arg_8h, int64_t arg_10h, int64_t arg_18h)
{
    int64_t *piVar1;
    char cVar2;
    int32_t iVar3;
    int64_t iVar4;
    uint64_t uVar5;
    int64_t iVar6;
    int64_t iVar7;
    undefined8 *puVar8;
    undefined8 uVar9;
    uint64_t uVar10;
    char extraout_DL;
    int64_t *piVar11;
    uint16_t *puVar12;
    int64_t *piVar13;
    int64_t in_stack_00000020;
    int64_t in_stack_00000040;
    unsigned long in_stack_00000080;
    int64_t var_20h;
    
    do {
        iVar4 = func_0xffffffff81d11dc0(900000);
        if (iVar4 == 0) {
            uVar5 = func_0xffffffff81365d00(data.ffffffffc02e5648, 0, 0x100);
            if ((uVar5 == 0) || (0xfffffffffffff000 < uVar5)) {
                func_0xffffffff811545a0(data.ffffffffc02e564e);
            } else {
                uVar10 = *(uint64_t *)(uVar5 + 0xb0);
                if ((uVar10 == 0) || (0xfffffffffffff000 < uVar10)) {
                    func_0xffffffff811545a0(data.ffffffffc02e566b);
                    func_0xffffffff81363340(uVar5);
                } else {
                    iVar4 = *(int64_t *)(uVar10 + 0x38);
                    iVar3 = (*_data.ffffffffc02d65c8)(iVar4);
                    if (iVar3 == 0) {
                        if (_data.ffffffffc02d65a8 != 0) {
                            func_0xffffffff81d0ec10();
                        }
                        if ((_data.ffffffffc02d65a0 == (code *)0x0) ||
                           (iVar7 = (*_data.ffffffffc02d65a0)(iVar4), iVar7 == 0)) {
                            uVar10 = sym.find_hidden_module(iVar4);
                        } else {
                            uVar10 = iVar7 + 0x18;
                        }
                        if (((uVar10 != 0) && (uVar10 < 0xfffffffffffff001)) &&
                           (iVar4 = sym.tb_lock_reserve(_data.ffffffffc02d61d8), iVar4 != 0)) {
                            puVar8 = (undefined8 *)sym.tb_event_data(iVar4);
                            *puVar8 = CONCAT71((unkint7)((uint64_t)_data.ffffffffc02d6208 >> 8), 
                                               (char)_data.ffffffffc02d6208 + extraout_DL);
                            puVar8[1] = 0x3000000054;
                            puVar8[2] = 0x2bc0000001c;
                            func_0xffffffff81d06100((int64_t)puVar8 + 0x1c, uVar10, 0x38);
                            iVar4 = _data.ffffffffc02d61d8;
                            *(undefined4 *)(puVar8 + 3) = 0;
                            sym.tb_unlock_commit(iVar4, in_stack_00000020, in_stack_00000040, in_stack_00000080);
                        }
                        if (_data.ffffffffc02d65a8 != 0) {
                            func_0xffffffff81d0db90();
                        }
                    }
                    func_0xffffffff81363340(uVar5);
                }
            }
            if ((_data.ffffffffc02d65b8 != 0) && (_data.ffffffffc02d65c8 != (code *)0x0)) {
                iVar4 = 0;
                do {
                    iVar7 = *(int64_t *)(_data.ffffffffc02d65b8 + iVar4 * 8);
                    iVar3 = (*_data.ffffffffc02d65c8)(iVar7);
                    if (iVar3 == 0) {
                        if (_data.ffffffffc02d65a8 != 0) {
                            func_0xffffffff81d0ec10();
                        }
                        iVar6 = (*_data.ffffffffc02d65a0)(iVar7);
                        if (iVar6 == 0) {
                            uVar5 = sym.find_hidden_module(iVar7);
                            if (((uVar5 != 0) && (uVar5 < 0xfffffffffffff001)) &&
                               (iVar7 = sym.tb_lock_reserve(_data.ffffffffc02d61d8), iVar7 != 0)) {
                                puVar8 = (undefined8 *)sym.tb_event_data(iVar7);
                                uVar9 = (*_data.ffffffffc02d6208)();
                                puVar8[1] = 0x3100580058;
                                *puVar8 = uVar9;
                                puVar8[2] = 0x2bd00000020;
code_r0xffffffffc02cb5d6:
                                func_0xffffffff81d06100(puVar8 + 4, uVar5, 0x38);
                                *(undefined4 *)(puVar8 + 3) = 0x380000;
                                goto code_r0xffffffffc02cb5ef;
                            }
                        } else {
                            uVar5 = iVar6 + 0x18;
                            iVar7 = sym.tb_lock_reserve(_data.ffffffffc02d61d8);
                            if (iVar7 != 0) {
                                puVar8 = (undefined8 *)sym.tb_event_data(iVar7);
                                uVar9 = (*_data.ffffffffc02d6208)();
                                puVar8[1] = 0x3100580058;
                                *puVar8 = uVar9;
                                puVar8[2] = 0x2bd00000020;
                                if ((uVar5 != 0) && (uVar5 < 0xfffffffffffff001)) goto code_r0xffffffffc02cb5d6;
                                *(undefined4 *)(puVar8 + 3) = 0;
code_r0xffffffffc02cb5ef:
                                *(int32_t *)((int64_t)puVar8 + 0x1c) = (int32_t)iVar4;
                                sym.tb_unlock_commit
                                          (_data.ffffffffc02d61d8, in_stack_00000020, in_stack_00000040, 
                                           in_stack_00000080);
                            }
                        }
                        if (_data.ffffffffc02d65a8 != 0) {
                            func_0xffffffff81d0db90();
                        }
                    }
                    if (iVar4 == 0x1c5) break;
                    iVar4 = iVar4 + 1;
                } while( true );
            }
            if (_data.ffffffffc02d65b0 != (int64_t *)0x0) {
                if (_data.ffffffffc02d65a8 != 0) {
                    func_0xffffffff81d0ec10();
                }
                func_0xffffffff81d12960(_data.ffffffffc02d65b0 + 2);
                piVar13 = (int64_t *)*_data.ffffffffc02d65b0 + -1;
                piVar11 = _data.ffffffffc02d65b0;
                if (_data.ffffffffc02d65b0 != (int64_t *)*_data.ffffffffc02d65b0) {
                    do {
                        while( true ) {
                            if (*piVar13 == 0) goto code_r0xffffffffc02cb760;
                            if ((((piVar13 != (int64_t *)0x0) && (piVar13[8] != 0)) &&
                                (_data.ffffffffc02d6590 != (code *)0x0)) &&
                               (iVar4 = (*_data.ffffffffc02d6590)(piVar13[8] + 0x18), piVar11 = _data.ffffffffc02d65b0,
                               iVar4 == 0)) break;
                            piVar1 = piVar13 + 1;
                            piVar13 = (int64_t *)*piVar1 + -1;
                            if (piVar11 == (int64_t *)*piVar1) goto code_r0xffffffffc02cb760;
                        }
                        uVar5 = piVar13[8] + 0x18;
                        iVar4 = sym.tb_lock_reserve(_data.ffffffffc02d61d8);
                        if (iVar4 != 0) {
                            puVar8 = (undefined8 *)sym.tb_event_data(iVar4);
                            uVar9 = (*_data.ffffffffc02d6208)();
                            *puVar8 = uVar9;
                            puVar8[1] = 0x3200000054;
                            puVar8[2] = 0x2be0000001c;
                            if ((uVar5 != 0) && (uVar5 < 0xfffffffffffff001)) {
                                func_0xffffffff81d06100((int64_t)puVar8 + 0x1c, uVar5, 0x38);
                            }
                            *(undefined4 *)(puVar8 + 3) = 0;
                            sym.tb_unlock_commit
                                      (_data.ffffffffc02d61d8, in_stack_00000020, in_stack_00000040, in_stack_00000080);
                        }
                        piVar1 = piVar13 + 1;
                        piVar13 = (int64_t *)*piVar1 + -1;
                        piVar11 = _data.ffffffffc02d65b0;
                    } while (_data.ffffffffc02d65b0 != (int64_t *)*piVar1);
                }
code_r0xffffffffc02cb760:
                func_0xffffffff81d12a00(piVar11 + 2);
                if (_data.ffffffffc02d65a8 != 0) {
                    func_0xffffffff81d0db90();
                }
            }
            if ((_data.ffffffffc02d65c0 != 0) && (_data.ffffffffc02d65c8 != (code *)0x0)) {
                iVar4 = 0;
                do {
                    puVar12 = (uint16_t *)(_data.ffffffffc02d65c0 + iVar4 * 0x10);
                    uVar5 = (uint64_t)puVar12[3] << 0x10 | (uint64_t)*(uint32_t *)(puVar12 + 4) << 0x20 |
                            (uint64_t)*puVar12;
                    if ((uVar5 != 0) && (iVar3 = (*_data.ffffffffc02d65c8)(uVar5), iVar3 == 0)) {
                        if (_data.ffffffffc02d65a8 != 0) {
                            func_0xffffffff81d0ec10();
                        }
                        iVar7 = (*_data.ffffffffc02d65a0)(uVar5);
                        if (iVar7 == 0) {
                            uVar5 = sym.find_hidden_module(uVar5);
                            if (((uVar5 != 0) && (uVar5 < 0xfffffffffffff001)) &&
                               (iVar7 = sym.tb_lock_reserve(_data.ffffffffc02d61d8), iVar7 != 0)) {
                                puVar8 = (undefined8 *)sym.tb_event_data(iVar7);
                                uVar9 = (*_data.ffffffffc02d6208)();
                                puVar8[1] = 0x3300000058;
                                *puVar8 = uVar9;
code_r0xffffffffc02cb877:
                                func_0xffffffff81d06100(puVar8 + 4, uVar5, 0x38);
                                *(undefined4 *)(puVar8 + 3) = 0;
                                goto code_r0xffffffffc02cb892;
                            }
                        } else {
                            uVar5 = iVar7 + 0x18;
                            iVar7 = sym.tb_lock_reserve(_data.ffffffffc02d61d8);
                            if (iVar7 != 0) {
                                puVar8 = (undefined8 *)sym.tb_event_data(iVar7);
                                uVar9 = (*_data.ffffffffc02d6208)();
                                puVar8[1] = 0x3300000058;
                                *puVar8 = uVar9;
                                if ((uVar5 != 0) && (uVar5 < 0xfffffffffffff001)) goto code_r0xffffffffc02cb877;
                                *(undefined4 *)(puVar8 + 3) = 0;
code_r0xffffffffc02cb892:
                                *(int32_t *)((int64_t)puVar8 + 0x1c) = (int32_t)iVar4;
                                sym.tb_unlock_commit
                                          (_data.ffffffffc02d61d8, in_stack_00000020, in_stack_00000040, 
                                           in_stack_00000080);
                            }
                        }
                        if (_data.ffffffffc02d65a8 != 0) {
                            func_0xffffffff81d0db90();
                        }
                    }
                    iVar4 = iVar4 + 1;
                } while (iVar4 != 0x100);
            }
        }
        cVar2 = func_0xffffffff81107500();
        if (cVar2 != '\0') {
            return 0;
        }
    } while( true );
}
