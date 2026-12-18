// elkeid module filter_ioctl_internal
// VA=0xffffffffc02cc470 body=0xffffffffc02cc476 size=3127 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Variable defined which should be unmapped: var_40h
// WARNING: [rz-ghidra] Detected overlap for variable var_44h

int32_t fcn.ffffffffc02cc476(unsigned long arg1, unsigned long arg2, int64_t arg3, int64_t arg_8h)
{
    undefined8 *puVar1;
    int64_t iVar2;
    int64_t iVar3;
    undefined8 *puVar4;
    uint8_t uVar5;
    uint8_t uVar6;
    uint16_t uVar7;
    uint16_t uVar8;
    uint32_t uVar9;
    undefined8 uVar10;
    undefined8 uVar11;
    bool bVar12;
    unsigned long uVar13;
    int16_t iVar14;
    uint32_t uVar15;
    int64_t *piVar16;
    uint8_t *puVar17;
    uint64_t uVar18;
    int64_t iVar19;
    unsigned long uVar20;
    code *pcVar21;
    undefined8 uVar22;
    uint32_t *puVar23;
    unsigned long uVar24;
    int16_t iVar25;
    int32_t iVar26;
    uint16_t *puVar27;
    uint64_t uVar28;
    int64_t *piVar29;
    uint8_t *puVar30;
    int32_t iVar31;
    int32_t unaff_R13D;
    code *pcVar32;
    int64_t iVar33;
    int64_t var_40h;
    
    uVar20 = _data.ffffffffc02d65e8;
    uVar24 = _data.ffffffffc02d65e0;
    iVar31 = (int32_t)arg1;
    if (iVar31 == 0x4e) {
        if (*(int32_t *)(arg2 + 0x18) == 4) {
            uVar15 = *(uint32_t *)(arg2 + 0x1c);
            *(undefined8 *)(arg2 + 0x10) = 4;
            if (uVar15 < 2) {
                func_0xffffffff811545a0(data.ffffffffc02e64a8);
                if (uVar15 != 0) goto code_r0xffffffffc02ccf05;
                uVar15 = 0;
            } else {
                do {
                    bVar12 = true;
                    puVar23 = (uint32_t *)(arg2 + 0x20);
                    do {
                        uVar9 = *puVar23;
                        if (puVar23[1] < uVar9) {
                            *puVar23 = puVar23[1];
                            bVar12 = false;
                            puVar23[1] = uVar9;
                        }
                        puVar23 = puVar23 + 1;
                    } while ((uint32_t *)(arg2 + 0x24 + (uint64_t)(uVar15 - 2) * 4) != puVar23);
                } while (!bVar12);
                func_0xffffffff811545a0(data.ffffffffc02e64a8);
code_r0xffffffffc02ccf05:
                uVar28 = 0;
                do {
                    iVar33 = uVar28 * 4;
                    iVar19 = uVar28 * 4;
                    uVar18 = uVar28 & 0xffffffff;
                    iVar2 = uVar28 * 4;
                    iVar3 = uVar28 * 4;
                    uVar28 = uVar28 + 1;
                    func_0xffffffff811545a0
                              (data.ffffffffc02e570c, uVar18, *(undefined *)(arg2 + 0x20 + iVar19), 
                               *(undefined *)(arg2 + 0x21 + iVar33), *(undefined *)(arg2 + 0x22 + iVar3), 
                               *(undefined *)(arg2 + 0x23 + iVar2));
                } while (uVar15 != uVar28);
            }
            do {
                LOCK();
                uVar24 = uVar20;
                uVar13 = arg2;
                if (uVar20 != _data.ffffffffc02d65e8) {
                    uVar24 = _data.ffffffffc02d65e8;
                    uVar13 = _data.ffffffffc02d65e8;
                }
                _data.ffffffffc02d65e8 = uVar13;
                UNLOCK();
                if (uVar24 == uVar20) {
                    if (uVar20 != 0) {
                        func_0xffffffff8117b660(uVar20, sym.psad_free_list_rcu);
                    }
                    break;
                }
                uVar20 = _data.ffffffffc02d65e8;
            } while (_data.ffffffffc02d65e8 != 0);
            iVar31 = uVar15 * 4;
        } else {
            if (*(int32_t *)(arg2 + 0x18) != 10) {
code_r0xffffffffc02cc636:
                iVar31 = 0;
                goto code_r0xffffffffc02ccaf3;
            }
            *(unsigned long *)(arg2 + 0x10) = arg2 + 0x20;
            uVar15 = *(uint32_t *)(arg2 + 0x1c);
            if (uVar15 < 2) {
                func_0xffffffff811545a0(data.ffffffffc02e64d0);
                if (uVar15 != 0) goto code_r0xffffffffc02cc9e5;
            } else {
                do {
                    iVar33 = 0x10;
                    bVar12 = true;
                    do {
                        puVar1 = (undefined8 *)(*(int64_t *)(arg2 + 0x10) + iVar33);
                        puVar4 = (undefined8 *)(*(int64_t *)(arg2 + 0x10) + -0x10 + iVar33);
                        iVar19 = 0;
                        while( true ) {
                            if (*(uint32_t *)((int64_t)puVar1 + iVar19) < *(uint32_t *)((int64_t)puVar4 + iVar19))
                            break;
                            if ((*(uint32_t *)((int64_t)puVar4 + iVar19) < *(uint32_t *)((int64_t)puVar1 + iVar19)) ||
                               (iVar19 = iVar19 + 4, iVar19 == 0x10)) goto code_r0xffffffffc02cc9cb;
                        }
                        uVar22 = puVar1[1];
                        uVar10 = *puVar4;
                        uVar11 = puVar4[1];
                        *puVar4 = *puVar1;
                        puVar4[1] = uVar22;
                        iVar19 = *(int64_t *)(arg2 + 0x10);
                        *(undefined8 *)(iVar19 + iVar33) = uVar10;
                        bVar12 = false;
                        *(undefined8 *)(iVar19 + 8 + iVar33) = uVar11;
code_r0xffffffffc02cc9cb:
                        iVar33 = iVar33 + 0x10;
                    } while (((uint64_t)(uVar15 - 2) + 2) * 0x10 != iVar33);
                } while (!bVar12);
                func_0xffffffff811545a0(data.ffffffffc02e64d0);
code_r0xffffffffc02cc9e5:
                uVar28 = 0;
                do {
                    puVar27 = (uint16_t *)(uVar28 * 0x10 + *(int64_t *)(arg2 + 0x10));
                    uVar18 = uVar28 & 0xffffffff;
                    uVar28 = uVar28 + 1;
                    func_0xffffffff811545a0
                              (data.ffffffffc02e64f8, uVar18, *puVar27 << 8 | *puVar27 >> 8, 
                               puVar27[1] << 8 | puVar27[1] >> 8, puVar27[2] << 8 | puVar27[2] >> 8, 
                               puVar27[3] << 8 | puVar27[3] >> 8, puVar27[4] << 8 | puVar27[4] >> 8, 
                               puVar27[5] << 8 | puVar27[5] >> 8, puVar27[6] << 8 | puVar27[6] >> 8, 
                               puVar27[7] << 8 | puVar27[7] >> 8);
                } while (uVar15 != uVar28);
            }
            do {
                LOCK();
                uVar20 = uVar24;
                uVar13 = arg2;
                if (uVar24 != _data.ffffffffc02d65e0) {
                    uVar20 = _data.ffffffffc02d65e0;
                    uVar13 = _data.ffffffffc02d65e0;
                }
                _data.ffffffffc02d65e0 = uVar13;
                UNLOCK();
                if (uVar20 == uVar24) {
                    if (uVar24 != 0) {
                        func_0xffffffff8117b660(uVar24, sym.psad_free_list_rcu);
                    }
                    break;
                }
                uVar24 = _data.ffffffffc02d65e0;
            } while (_data.ffffffffc02d65e0 != 0);
            iVar31 = uVar15 * 0x10;
        }
        iVar31 = iVar31 + 8;
        if (0 < iVar31) {
            return iVar31;
        }
    } else {
        iVar26 = (int32_t)arg3;
        if (iVar31 < 0x4f) {
            if (iVar31 == 0x44) {
                uVar22 = func_0xffffffff81d127d0(data.ffffffffc02d65f0);
                if (_data.ffffffffc02d65d0 != (int64_t *)0x0) {
                    piVar16 = _data.ffffffffc02d65d0;
                    do {
                        if (*(int64_t *)arg2 == piVar16[2]) {
                            iVar33 = *piVar16;
                            piVar29 = (int64_t *)piVar16[1];
                            *piVar29 = iVar33;
                            if (iVar33 != 0) {
                                *(int64_t **)(iVar33 + 8) = piVar29;
                            }
                            *piVar16 = -0x2152ffffffffff00;
                            piVar16[1] = -0x2152fffffffffede;
                            func_0xffffffff81d12650(data.ffffffffc02d65f0, uVar22);
                            iVar31 = 0;
                            func_0xffffffff812dc810(piVar16);
                            goto code_r0xffffffffc02ccaf3;
                        }
                        piVar16 = (int64_t *)*piVar16;
                    } while (piVar16 != (int64_t *)0x0);
                }
                func_0xffffffff81d12650(data.ffffffffc02d65f0, uVar22);
                goto code_r0xffffffffc02ccd86;
            }
            if (iVar31 < 0x44) {
                if (iVar31 != 0x41) {
                    if (iVar31 != 0x42) {
                        if ((arg2 != 0) && (0 < iVar26)) goto code_r0xffffffffc02cc7f3;
                        goto code_r0xffffffffc02ccd86;
                    }
                    pcVar32 = data.ffffffffc02d65f8;
                    uVar15 = func_0xffffffff81d127d0(data.ffffffffc02d65f8);
                    uVar28 = (uint64_t)uVar15;
                    if (_data.ffffffffc02d65d8 != 0) {
                        iVar33 = _data.ffffffffc02d65d8;
code_r0xffffffffc02cc686:
                        if (*(uint64_t *)(iVar33 + 0x18) <= *(uint64_t *)arg2) {
                            if (*(uint64_t *)(iVar33 + 0x18) < *(uint64_t *)arg2) {
code_r0xffffffffc02cc6f0:
                                iVar33 = *(int64_t *)(iVar33 + 8);
                                goto code_r0xffffffffc02cc6d9;
                            }
                            uVar7 = *(uint16_t *)(arg2 + 8);
                            if (*(uint16_t *)(iVar33 + 0x20) <= uVar7) {
                                if (*(uint16_t *)(iVar33 + 0x20) < uVar7) goto code_r0xffffffffc02cc6f0;
                                if (uVar7 != 0) {
                                    uVar18 = 0;
                                    while( true ) {
                                        uVar5 = *(uint8_t *)(arg2 + 0x10 + uVar18);
                                        uVar6 = *(uint8_t *)(iVar33 + 0x28 + uVar18);
                                        if (uVar5 < uVar6) break;
                                        if (uVar6 < uVar5) goto code_r0xffffffffc02cc6f0;
                                        uVar18 = uVar18 + 1;
                                        if (uVar7 == uVar18) goto code_r0xffffffffc02ccc3f;
                                    }
                                    goto code_r0xffffffffc02cc6d5;
                                }
code_r0xffffffffc02ccc3f:
                                func_0xffffffff81cf0e00(iVar33, data.ffffffffc02d65d8);
                                func_0xffffffff81d12650(data.ffffffffc02d65f8, uVar28);
                                iVar31 = 0;
                                func_0xffffffff812dc810(iVar33);
                                goto code_r0xffffffffc02ccaf3;
                            }
                        }
code_r0xffffffffc02cc6d5:
                        iVar33 = *(int64_t *)(iVar33 + 0x10);
code_r0xffffffffc02cc6d9:
                        if (iVar33 == 0) goto code_r0xffffffffc02cc6de;
                        goto code_r0xffffffffc02cc686;
                    }
                    goto code_r0xffffffffc02cc6de;
                }
                if (arg2 == 0) {
                    return -0x16;
                }
                piVar16 = (int64_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0x2dc0, 0x38);
                if (piVar16 != (int64_t *)0x0) {
                    pcVar32 = data.ffffffffc02d65f8;
                    piVar16[3] = *(int64_t *)arg2;
                    piVar16[4] = *(int64_t *)(arg2 + 8);
                    piVar16[5] = *(int64_t *)(arg2 + 0x10);
                    piVar16[6] = *(int64_t *)(arg2 + 0x18);
                    uVar15 = func_0xffffffff81d127d0(data.ffffffffc02d65f8);
                    uVar28 = (uint64_t)uVar15;
                    if (_data.ffffffffc02d65d8 == 0) {
                        iVar19 = 0;
                        pcVar21 = data.ffffffffc02d65d8;
code_r0xffffffffc02ccc0f:
                        *piVar16 = iVar19;
                        piVar16[1] = 0;
                        piVar16[2] = 0;
                        *(int64_t **)pcVar21 = piVar16;
                        iVar31 = 0;
                        func_0xffffffff81cf12c0(piVar16, data.ffffffffc02d65d8);
                        func_0xffffffff81d12650(data.ffffffffc02d65f8, uVar28);
                        goto code_r0xffffffffc02ccbfd;
                    }
                    iVar33 = _data.ffffffffc02d65d8;
code_r0xffffffffc02cc771:
                    iVar19 = iVar33;
                    if (*(uint64_t *)(iVar19 + 0x18) <= (uint64_t)piVar16[3]) {
                        if (*(uint64_t *)(iVar19 + 0x18) < (uint64_t)piVar16[3]) {
code_r0xffffffffc02cc7d9:
                            pcVar21 = (code *)(iVar19 + 8);
                            goto code_r0xffffffffc02cc7c8;
                        }
                        uVar7 = *(uint16_t *)(piVar16 + 4);
                        if (*(uint16_t *)(iVar19 + 0x20) <= uVar7) {
                            if (*(uint16_t *)(iVar19 + 0x20) < uVar7) goto code_r0xffffffffc02cc7d9;
                            if (uVar7 != 0) {
                                iVar33 = 0x28;
                                while( true ) {
                                    if (*(uint8_t *)((int64_t)piVar16 + iVar33) < *(uint8_t *)(iVar19 + iVar33)) break;
                                    if (*(uint8_t *)(iVar19 + iVar33) < *(uint8_t *)((int64_t)piVar16 + iVar33))
                                    goto code_r0xffffffffc02cc7d9;
                                    iVar33 = iVar33 + 1;
                                    if ((uint64_t)uVar7 + 0x28 == iVar33) goto code_r0xffffffffc02ccbe5;
                                }
                                goto code_r0xffffffffc02cc7c4;
                            }
                            goto code_r0xffffffffc02ccbe5;
                        }
                    }
code_r0xffffffffc02cc7c4:
                    pcVar21 = (code *)(iVar19 + 0x10);
code_r0xffffffffc02cc7c8:
                    iVar33 = *(int64_t *)pcVar21;
                    if (*(int64_t *)pcVar21 == 0) goto code_r0xffffffffc02ccc0f;
                    goto code_r0xffffffffc02cc771;
                }
            } else {
                if (iVar31 == 0x45) {
                    sym.image_md5_enum();
                    goto code_r0xffffffffc02cc636;
                }
                if ((0 < iVar26) && (arg2 != 0)) goto code_r0xffffffffc02cc7f3;
                if (iVar31 == 0x4a) {
                    if (arg2 == 0) {
                        return -0x16;
                    }
code_r0xffffffffc02cccb1:
                    uVar28 = (uint64_t)iVar26;
                    piVar16 = (int64_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0x2dc0, 0x30);
                    if (piVar16 != (int64_t *)0x0) {
                        piVar16[3] = arg2;
                        pcVar32 = data.ffffffffc02d6600;
                        uVar15 = func_0xffffffff81cf3690(arg2);
                        *(uint32_t *)(piVar16 + 5) = uVar15;
                        iVar33 = sym.hash_murmur_OAAT64(arg2, (uint64_t)uVar15);
                        piVar16[4] = iVar33;
                        func_0xffffffff81d127d0(data.ffffffffc02d6600);
                        pcVar21 = data.ffffffffc02d6618;
                        iVar33 = _data.ffffffffc02d6618;
                        if (_data.ffffffffc02d6618 != 0) {
                            iVar19 = _data.ffffffffc02d6618;
                            do {
                                iVar33 = iVar19;
                                pcVar21 = (code *)(iVar33 + 0x10);
                                if (*(uint64_t *)(iVar33 + 0x20) <= (uint64_t)piVar16[4]) {
                                    if ((uint64_t)piVar16[4] <= *(uint64_t *)(iVar33 + 0x20))
                                    goto code_r0xffffffffc02ccbe5;
                                    pcVar21 = (code *)(iVar33 + 8);
                                }
                                iVar19 = *(int64_t *)pcVar21;
                            } while (*(int64_t *)pcVar21 != 0);
                        }
                        *piVar16 = iVar33;
                        piVar16[1] = 0;
                        piVar16[2] = 0;
                        *(int64_t **)pcVar21 = piVar16;
                        func_0xffffffff81cf12c0(piVar16, data.ffffffffc02d6618);
                        _data.ffffffffc02d6610 = _data.ffffffffc02d6610 + 1;
                        func_0xffffffff81d12650(data.ffffffffc02d6600, uVar28);
                        return 0;
                    }
                } else {
                    if (iVar31 != 0x46) goto code_r0xffffffffc02ccd86;
                    if (arg2 == 0) {
                        return -0x16;
                    }
code_r0xffffffffc02ccb1c:
                    uVar28 = (uint64_t)iVar26;
                    piVar16 = (int64_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd0, 0x2dc0, 0x30);
                    if (piVar16 != (int64_t *)0x0) {
                        piVar16[3] = arg2;
                        pcVar32 = data.ffffffffc02d6608;
                        uVar15 = func_0xffffffff81cf3690(arg2);
                        *(uint32_t *)(piVar16 + 5) = uVar15;
                        iVar33 = sym.hash_murmur_OAAT64(arg2, (uint64_t)uVar15);
                        piVar16[4] = iVar33;
                        func_0xffffffff81d127d0(data.ffffffffc02d6608);
                        pcVar21 = data.ffffffffc02d6620;
                        iVar33 = _data.ffffffffc02d6620;
                        if (_data.ffffffffc02d6620 != 0) {
                            iVar19 = _data.ffffffffc02d6620;
                            do {
                                iVar33 = iVar19;
                                pcVar21 = (code *)(iVar33 + 0x10);
                                if (*(uint64_t *)(iVar33 + 0x20) <= (uint64_t)piVar16[4]) {
                                    if ((uint64_t)piVar16[4] <= *(uint64_t *)(iVar33 + 0x20))
                                    goto code_r0xffffffffc02ccbe5;
                                    pcVar21 = (code *)(iVar33 + 8);
                                }
                                iVar19 = *(int64_t *)pcVar21;
                            } while (*(int64_t *)pcVar21 != 0);
                        }
                        *piVar16 = iVar33;
                        piVar16[1] = 0;
                        piVar16[2] = 0;
                        *(int64_t **)pcVar21 = piVar16;
                        func_0xffffffff81cf12c0(piVar16, data.ffffffffc02d6620);
                        _data.ffffffffc02d6614 = _data.ffffffffc02d6614 + 1;
                        func_0xffffffff81d12650(data.ffffffffc02d6608, uVar28);
                        return 0;
                    }
                }
            }
            iVar31 = -0xc;
            goto code_r0xffffffffc02ccbfd;
        }
        if (iVar31 < 0x65) {
            if (iVar31 < 99) {
                if (iVar31 == 0x62) {
                    uVar7 = *(uint16_t *)arg2;
                    if ((((0x1c < uVar7) && (uVar7 < 0x4000)) && ((int32_t)(uint32_t)uVar7 <= iVar26)) &&
                       (*(int16_t *)(arg2 + 2) == 4)) {
                        puVar27 = (uint16_t *)(arg2 + 0xc);
                        iVar31 = 0;
                        do {
                            uVar8 = puVar27[1];
                            if (uVar8 != 0) {
                                if (((uint32_t)uVar7 <= *puVar27 + 0x1c) ||
                                   ((uint32_t)uVar7 < *puVar27 + 0x1d + (uint32_t)uVar8)) goto code_r0xffffffffc02ccd86;
                                iVar31 = uVar8 + 1 + iVar31;
                            }
                            puVar27 = puVar27 + 2;
                        } while ((uint16_t *)(arg2 + 0x1c) != puVar27);
                        if (iVar31 != 0) {
                            piVar16 = (int64_t *)func_0xffffffff812dc640((int64_t)(iVar31 * 3 + 0x6c), 0x2dc0);
                            if (piVar16 != (int64_t *)0x0) {
                                piVar16[2] = *(int64_t *)(arg2 + 4);
                                iVar14 = *(int16_t *)(arg2 + 2);
                                *(int16_t *)(piVar16 + 0xd) = iVar14;
                                if (iVar14 != 0) {
                                    piVar29 = (int64_t *)(uint64_t)((int32_t)piVar16 + 0x18);
                                    iVar33 = 0;
                                    iVar26 = 0;
                                    do {
                                        uVar7 = *(uint16_t *)(arg2 + 0xe + iVar33 * 4);
                                        if (uVar7 != 0) {
                                            *(uint16_t *)(piVar29 + 2) = uVar7;
                                            *(int32_t *)((uint64_t)(uint32_t)(iVar31 * 2) - 0x34) = iVar26;
                                            *piVar29 = (int64_t)piVar16 + (int64_t)(int32_t)(uint32_t)uVar7 * 2 + 0x6c;
                                            iVar19 = (int64_t)piVar16 + (int64_t)(iVar26 + unaff_R13D) + 0x6c;
                                            uVar8 = *(uint16_t *)(arg2 + 0xc + iVar33 * 4);
                                            piVar29[1] = iVar19;
                                            func_0xffffffff81d05fe0
                                                      (iVar19, arg2 + 0x1c + (uint64_t)uVar8, (uint64_t)uVar7 + 1);
                                            iVar26 = *(int32_t *)((uint64_t)(uint32_t)(iVar31 * 2) - 0x34);
                                            *(undefined2 *)*piVar29 = 0xffff;
                                            iVar14 = -1;
                                            iVar25 = 0;
                                            do {
                                                if ((iVar14 == -1) ||
                                                   (*(char *)(piVar29[1] + (int64_t)iVar25) ==
                                                    *(char *)(piVar29[1] + (int64_t)iVar14))) {
                                                    iVar25 = iVar25 + 1;
                                                    iVar14 = iVar14 + 1;
                                                    *(int16_t *)(*piVar29 + (int64_t)iVar25 * 2) = iVar14;
                                                } else {
                                                    iVar14 = *(int16_t *)(*piVar29 + (int64_t)iVar14 * 2);
                                                }
                                            } while (iVar25 < (int16_t)piVar29[2]);
                                            iVar26 = iVar26 + 1 + (int32_t)(int16_t)piVar29[2];
                                        }
                                        iVar33 = iVar33 + 1;
                                        piVar29 = (int64_t *)((int64_t)piVar29 + 0x14);
                                    } while ((int32_t)iVar33 < (int32_t)(uint32_t)*(uint16_t *)(arg2 + 2));
                                }
                                uVar22 = func_0xffffffff81d127d0(data.ffffffffc02d65f0);
                                *piVar16 = (int64_t)_data.ffffffffc02d65d0;
                                if (_data.ffffffffc02d65d0 != (int64_t *)0x0) {
                                    _data.ffffffffc02d65d0[1] = (int64_t)piVar16;
                                }
                                iVar31 = 0;
                                _data.ffffffffc02d65d0 = piVar16;
                                piVar16[1] = (int64_t)data.ffffffffc02d65d0;
                                func_0xffffffff81d12650(data.ffffffffc02d65f0, uVar22);
                                goto code_r0xffffffffc02ccaf3;
                            }
                        }
                    }
                } else {
                    if ((arg2 != 0) && (0 < iVar26)) goto code_r0xffffffffc02cc7f3;
                    if (iVar31 == 0x59) goto code_r0xffffffffc02cc889;
                }
            }
code_r0xffffffffc02ccd86:
            iVar31 = -0x16;
        } else {
            if (iVar31 == 0x65) {
                sym.rule_enum.constprop.0();
                iVar31 = 0;
                goto code_r0xffffffffc02ccaf3;
            }
            if ((arg2 == 0) || (iVar26 < 1)) {
                uVar15 = func_0xffffffff81cf36b0(arg2, (int64_t)iVar26);
                if (iVar31 != 0x6d) {
                    if (0x6d < iVar31) {
                        if (iVar31 == 0x7a) goto code_r0xffffffffc02ccc68;
                        if (iVar31 == 0x7d) goto code_r0xffffffffc02ccad5;
                    }
                    goto code_r0xffffffffc02ccd86;
                }
            } else {
code_r0xffffffffc02cc7f3:
                puVar17 = (uint8_t *)((arg2 - 1) + (int64_t)iVar26);
                if (arg2 <= puVar17) {
                    do {
                        if ((*(uint8_t *)((uint64_t)*puVar17 - 0x7df78160) & 0x20) == 0) break;
                        *puVar17 = 0;
                        puVar17 = puVar17 + -1;
                    } while (arg2 <= puVar17);
                    puVar30 = (uint8_t *)arg2;
                    if (arg2 < puVar17) {
                        do {
                            if ((*(uint8_t *)((uint64_t)*puVar30 - 0x7df78160) & 0x20) == 0) {
                                if ((arg2 < puVar30) && (puVar30 < puVar17)) {
                                    func_0xffffffff81d06100(arg2, puVar30, (int64_t)puVar17 - (int64_t)puVar30);
                                    *(undefined *)(arg2 + (int64_t)(int32_t)((int64_t)puVar17 - (int64_t)puVar30)) = 0;
                                }
                                break;
                            }
                            puVar30 = puVar30 + 1;
                        } while (puVar30 != puVar17);
                    }
                }
                uVar15 = func_0xffffffff81cf36b0(arg2, (int64_t)iVar26);
                if (iVar31 != 0x6d) {
                    if (iVar31 < 0x6e) {
                        if (iVar31 == 0x4a) goto code_r0xffffffffc02cccb1;
                        if (iVar31 == 0x59) {
code_r0xffffffffc02cc889:
                            pcVar32 = data.ffffffffc02d6608;
                            uVar15 = func_0xffffffff81d127d0(data.ffffffffc02d6608);
                            iVar33 = _data.ffffffffc02d6620;
                            uVar28 = (uint64_t)uVar15;
                            uVar15 = func_0xffffffff81cf3690(arg2);
                            uVar18 = sym.hash_murmur_OAAT64(arg2, (uint64_t)uVar15);
code_r0xffffffffc02cc8b4:
                            if (iVar33 != 0) {
                                while (uVar18 < *(uint64_t *)(iVar33 + 0x20)) {
                                    iVar33 = *(int64_t *)(iVar33 + 0x10);
                                    if (iVar33 == 0) goto code_r0xffffffffc02cc6de;
                                }
                                if (*(uint64_t *)(iVar33 + 0x20) < uVar18) goto code_r0xffffffffc02cce26;
                                func_0xffffffff81cf0e00(iVar33, data.ffffffffc02d6620);
                                _data.ffffffffc02d6614 = _data.ffffffffc02d6614 + -1;
code_r0xffffffffc02ccfc8:
                                func_0xffffffff81d12650(pcVar32, uVar28);
                                if (*(int64_t *)(iVar33 + 0x18) != 0) {
                                    func_0xffffffff812dc810();
                                }
                                iVar31 = 0;
                                func_0xffffffff812dc810(iVar33);
                                goto code_r0xffffffffc02ccaf3;
                            }
                            goto code_r0xffffffffc02cc6de;
                        }
                        if (iVar31 == 0x46) goto code_r0xffffffffc02ccb1c;
code_r0xffffffffc02ccc99:
                        iVar31 = -0x16;
                        goto code_r0xffffffffc02ccbfd;
                    }
                    if (iVar31 == 0x7a) {
code_r0xffffffffc02ccc68:
                        uVar22 = sym.hash_murmur_OAAT64(arg2, (uint64_t)uVar15);
                        iVar31 = sym.execve_exe_check(arg2, &stack0xfffffffffffffff0, uVar22);
                        func_0xffffffff811545a0(data.ffffffffc02e6528, iVar31, arg2);
                    } else {
                        if (iVar31 != 0x7d) goto code_r0xffffffffc02ccc99;
code_r0xffffffffc02ccad5:
                        iVar31 = sym.execve_argv_check(arg2, &stack0xfffffffffffffff0);
                        func_0xffffffff811545a0(data.ffffffffc02e6550, iVar31, arg2);
                    }
                    goto code_r0xffffffffc02ccaf3;
                }
            }
            uVar28 = (uint64_t)iVar26;
            pcVar32 = data.ffffffffc02d6600;
            uVar22 = func_0xffffffff81d127d0(data.ffffffffc02d6600);
            iVar33 = _data.ffffffffc02d6618;
            uVar15 = func_0xffffffff81cf3690(arg2, uVar22);
            uVar18 = sym.hash_murmur_OAAT64(arg2, (uint64_t)uVar15);
            for (; iVar33 != 0; iVar33 = *(int64_t *)(iVar33 + 8)) {
                while (uVar18 < *(uint64_t *)(iVar33 + 0x20)) {
                    iVar33 = *(int64_t *)(iVar33 + 0x10);
                    if (iVar33 == 0) goto code_r0xffffffffc02cc6de;
                }
                if (uVar18 <= *(uint64_t *)(iVar33 + 0x20)) {
                    func_0xffffffff81cf0e00(iVar33, data.ffffffffc02d6618);
                    _data.ffffffffc02d6610 = _data.ffffffffc02d6610 + -1;
                    goto code_r0xffffffffc02ccfc8;
                }
            }
code_r0xffffffffc02cc6de:
            iVar31 = 0;
            func_0xffffffff81d12650(pcVar32, uVar28);
        }
    }
code_r0xffffffffc02ccaf3:
    if (arg2 == 0) {
        return iVar31;
    }
code_r0xffffffffc02ccbfd:
    func_0xffffffff812dc810(arg2);
    return iVar31;
code_r0xffffffffc02ccbe5:
    func_0xffffffff81d12650(pcVar32, uVar28);
    iVar31 = -0x72;
    func_0xffffffff812dc810(piVar16);
    goto code_r0xffffffffc02ccbfd;
code_r0xffffffffc02cce26:
    iVar33 = *(int64_t *)(iVar33 + 8);
    goto code_r0xffffffffc02cc8b4;
}
