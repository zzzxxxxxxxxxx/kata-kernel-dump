// elkeid module trace_ioctl_pipe
// VA=0xffffffffc02b1460 body=0xffffffffc02b1466 size=425 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: [rz-ghidra] Detected overlap for variable var_ach
// WARNING: [rz-ghidra] Detected overlap for variable var_b0h

uint64_t fcn.ffffffffc02b1466(int64_t arg1, unsigned long arg2, int64_t arg3)
{
    unsigned long arg1_00;
    unsigned long arg1_01;
    uint8_t uVar1;
    char cVar2;
    int32_t iVar3;
    uint32_t uVar4;
    code *pcVar5;
    int64_t iVar6;
    undefined8 uVar7;
    int64_t iVar8;
    uint64_t extraout_RDX;
    uint32_t uVar9;
    uint64_t uVar10;
    unsigned long *puVar11;
    unsigned long *arg1_02;
    uint8_t uVar12;
    code *pcVar13;
    uint64_t uVar14;
    int64_t in_GS_OFFSET;
    undefined8 in_XMM2_Qa;
    uint64_t uStack_f8;
    undefined8 var_b0h;
    unsigned long var_a8h;
    int64_t var_38h;
    
    puVar11 = &var_b0h;
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    iVar6 = *(int64_t *)(arg1 + 200);
    uVar4 = (uint32_t)arg2;
    if (uVar4 == 0xd00dbef0) {
        puVar11 = &var_a8h;
        for (iVar8 = 0xe; iVar8 != 0; iVar8 = iVar8 + -1) {
            *puVar11 = 0;
            puVar11 = puVar11 + 1;
        }
        puVar11 = &var_a8h;
        arg1_02 = *(unsigned long **)(iVar6 + 0x10);
        arg2 = (unsigned long)puVar11;
        sym.tb_stat((int64_t)arg1_02, (int64_t)puVar11, in_XMM2_Qa, 0);
        if (arg3 < 0) goto code_r0xffffffffc02b15a5;
        iVar6 = func_0xffffffff81715e50(arg3, puVar11, 0x70);
        uVar10 = (uint64_t)(-(uint32_t)(iVar6 == 0) & 0x7e) - 0xe;
        arg1_02 = (unsigned long *)arg3;
    } else {
        arg1_02 = (unsigned long *)(arg2 & 0xffffffff);
        if (uVar4 == 0xd00dbef1) {
            var_b0h = 0;
            var_a8h = 0;
            if (-1 < arg3) {
                arg1_02 = &var_a8h;
                arg2 = arg3;
                iVar6 = func_0xffffffff81715de0(arg1_02, arg3, 8);
                if ((iVar6 == 0) && (7 < (uint32_t)var_a8h)) {
                    pcVar13 = data.ffffffffc02d4680;
                    iVar3 = 8;
                    pcVar5 = data.ffffffffc02d4680;
                    do {
                        iVar3 = iVar3 + *(int32_t *)pcVar5;
                        pcVar5 = pcVar5 + 0x10;
                    } while (pcVar5 != (code *)0xffffffffc02d49b0);
                    var_b0h = CONCAT44(0x33, iVar3);
                    arg1_02 = (unsigned long *)arg3;
                    iVar6 = func_0xffffffff81715e50(arg3, &var_b0h, 8);
                    arg2 = (unsigned long)puVar11;
                    if (iVar6 == 0) {
                        uVar10 = 8;
                        if ((uint32_t)var_b0h <= (uint32_t)var_a8h) {
                            do {
                                uVar14 = (uint64_t)*(uint32_t *)pcVar13;
                                puVar11 = *(unsigned long **)(pcVar13 + 8);
                                arg1_02 = (unsigned long *)(uVar10 + arg3);
                                if (0x7fffffff < uVar14) {
    // WARNING: Does not return
                                    pcVar5 = (code *)invalidInstructionException();
                                    (*pcVar5)();
                                }
                                iVar6 = func_0xffffffff81715e50(arg1_02, puVar11, uVar14);
                                if (iVar6 != 0) break;
                                pcVar13 = pcVar13 + 0x10;
                                uVar10 = uVar10 + uVar14;
                            } while (pcVar13 != (code *)0xffffffffc02d49b0);
                        }
                        goto code_r0xffffffffc02b14c2;
                    }
                }
            }
        } else if ((uVar4 & 0xffffff00) == 0xd00dbf00) {
            iVar3 = (*_data.ffffffffc02d5cb0)();
            uVar10 = (uint64_t)iVar3;
            puVar11 = (unsigned long *)arg3;
            goto code_r0xffffffffc02b14c2;
        }
code_r0xffffffffc02b15a5:
        puVar11 = (unsigned long *)arg2;
        uVar10 = 0xffffffffffffffea;
    }
code_r0xffffffffc02b14c2:
    if (var_38h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar10;
    }
    func_0xffffffff81d051b0();
    func_0xffffffff81d0ec10(data.ffffffffc02d5180);
    if (((**(uint64_t **)(in_GS_OFFSET + 0x31f80) & 4) == 0) ||
       ((*(uint8_t *)((int64_t)*(uint64_t **)(in_GS_OFFSET + 0x31f80) + 0x7e9) & 1) == 0)) {
        uStack_f8 = 0xfffffffffffffff7;
        arg1_00 = arg1_02[0x19];
        if (arg1_00 == 0) goto code_r0xffffffffc02b1681;
        uVar1 = sym.tb_record_is_on(*(undefined8 *)(arg1_00 + 0x10));
        if (uVar1 != 0) {
            arg1_01 = arg1_02[0x19];
            do {
                iVar3 = sym.trace_is_empty(arg1_01);
                if (iVar3 == 0) {
                    iVar3 = sym.trace_is_empty(arg1_00);
                    if (iVar3 == 0) {
                        uVar4 = *(uint32_t *)(arg1_00 + 0x80);
                        uStack_f8 = 0;
                        if (*(uint32_t *)0xffffffff82b73430 <= uVar4) goto code_r0xffffffffc02b1898;
                        do {
                            uVar9 = 0;
                            if (-1 < (int32_t)uVar4) {
                                uVar9 = uVar4;
                            }
                            iVar3 = uVar9 - 1;
                            while( true ) {
                                uVar12 = 0;
                                do {
                                    uVar4 = func_0xffffffff81712350
                                                      (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, 
                                                       (int64_t)(iVar3 + 1));
                                    if (((iVar3 < (int32_t)uVar9 & uVar12) != 0) && ((int32_t)uVar9 <= (int32_t)uVar4))
                                    goto code_r0xffffffffc02b1681;
                                    iVar3 = -1;
                                    uVar12 = uVar1;
                                } while (*(uint32_t *)0xffffffff82b73430 <= uVar4);
                                while( true ) {
                                    uVar10 = (uint64_t)uVar4;
                                    cVar2 = sym.tb_empty_cpu(*(int64_t *)(arg1_00 + 0x10), uVar10);
                                    if ((cVar2 == '\0') &&
                                       (iVar6 = sym.tb_peek(*(undefined8 *)(arg1_00 + 0x10), uVar10, arg1_00 + 0x88, 
                                                            arg1_00 + 0x78), iVar6 != 0)) break;
                                    do {
                                        uVar4 = func_0xffffffff81712350
                                                          (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, 
                                                           (int64_t)((int32_t)uVar10 + 1));
                                        if (((int32_t)uVar10 < (int32_t)uVar9) && ((int32_t)uVar9 <= (int32_t)uVar4))
                                        goto code_r0xffffffffc02b1681;
                                        uVar10 = 0xffffffff;
                                    } while (*(uint32_t *)0xffffffff82b73430 <= uVar4);
                                }
                                *(int64_t *)(arg1_00 + 0x18) = iVar6;
                                *(uint32_t *)(arg1_00 + 0x80) = uVar4;
                                uVar4 = sym.tb_event_size(iVar6);
                                if ((int32_t)uVar4 < 1) goto code_r0xffffffffc02b1681;
                                uVar10 = uVar4 + uStack_f8;
                                if (extraout_RDX < uVar10) goto code_r0xffffffffc02b1681;
                                uVar7 = sym.tb_event_data(*(int64_t *)(arg1_00 + 0x18));
                                iVar6 = func_0xffffffff81715e50
                                                  ((undefined *)((int64_t)puVar11 + uStack_f8), uVar7, (uint64_t)uVar4);
                                if (iVar6 != 0) goto code_r0xffffffffc02b1681;
                                sym.tb_consume(*(undefined8 *)(arg1_00 + 0x10), *(undefined4 *)(arg1_00 + 0x80), 
                                               arg1_00 + 0x88, arg1_00 + 0x78);
                                uVar4 = *(int32_t *)(arg1_00 + 0x80) + 1;
                                *(uint32_t *)(arg1_00 + 0x80) = uVar4;
                                uStack_f8 = uVar10;
                                if (extraout_RDX < uVar10 + 0x20) goto code_r0xffffffffc02b1681;
                                if (uVar4 < *(uint32_t *)0xffffffff82b73430) break;
code_r0xffffffffc02b1898:
                                uVar9 = 0;
                                iVar3 = -1;
                            }
                        } while( true );
                    }
                    goto code_r0xffffffffc02b1678;
                }
                if ((*(uint8_t *)((int64_t)arg1_02 + 0x49) & 8) != 0) {
                    uStack_f8 = 0xfffffffffffffff5;
                    goto code_r0xffffffffc02b1681;
                }
                func_0xffffffff81d0db90(data.ffffffffc02d5180);
                iVar3 = sym.tb_wait(*(undefined8 *)(arg1_01 + 0x10), 0xffffffff, 0);
                func_0xffffffff81d0ec10(data.ffffffffc02d5180);
            } while (iVar3 == 0);
            uStack_f8 = (uint64_t)iVar3;
            goto code_r0xffffffffc02b1681;
        }
    }
code_r0xffffffffc02b1678:
    uStack_f8 = 0;
code_r0xffffffffc02b1681:
    func_0xffffffff81d0db90(data.ffffffffc02d5180);
    return uStack_f8;
}
