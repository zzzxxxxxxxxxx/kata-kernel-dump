// elkeid module trace_read_pipe
// VA=0xffffffffc02b1610 body=0xffffffffc02b1616 size=706 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: [rz-ghidra] Detected overlap for variable var_100h

uint64_t sym.trace_read_pipe(int64_t arg1, int64_t arg2, unsigned long arg3, int64_t arg_10h)
{
    int64_t arg1_00;
    uint8_t uVar1;
    char cVar2;
    int32_t iVar3;
    uint32_t uVar4;
    int64_t iVar5;
    undefined8 uVar6;
    uint32_t uVar7;
    uint8_t uVar8;
    uint64_t uVar9;
    int64_t in_GS_OFFSET;
    int64_t var_101h;
    int64_t var_f8h;
    unsigned long var_f0h;
    int64_t var_e8h;
    int64_t var_98h;
    uint64_t uStack_48;
    
    func_0xffffffff81d0ec10(data.ffffffffc02d5180);
    if (((**(uint64_t **)(in_GS_OFFSET + 0x31f80) & 4) == 0) ||
       ((*(uint8_t *)((int64_t)*(uint64_t **)(in_GS_OFFSET + 0x31f80) + 0x7e9) & 1) == 0)) {
        uStack_48 = 0xfffffffffffffff7;
        arg1_00 = *(int64_t *)(arg1 + 200);
        if (arg1_00 == 0) goto code_r0xffffffffc02b1681;
        uVar1 = sym.tb_record_is_on(*(undefined8 *)(arg1_00 + 0x10));
        if (uVar1 != 0) {
            iVar5 = *(int64_t *)(arg1 + 200);
            do {
                iVar3 = sym.trace_is_empty(iVar5);
                if (iVar3 == 0) {
                    iVar3 = sym.trace_is_empty(arg1_00);
                    if (iVar3 == 0) {
                        uVar4 = *(uint32_t *)(arg1_00 + 0x80);
                        uStack_48 = 0;
                        if (*(uint32_t *)0xffffffff82b73430 <= uVar4) goto code_r0xffffffffc02b1898;
                        do {
                            uVar7 = 0;
                            if (-1 < (int32_t)uVar4) {
                                uVar7 = uVar4;
                            }
                            iVar3 = uVar7 - 1;
                            while( true ) {
                                uVar8 = 0;
                                do {
                                    uVar4 = func_0xffffffff81712350
                                                      (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, 
                                                       (int64_t)(iVar3 + 1));
                                    if (((iVar3 < (int32_t)uVar7 & uVar8) != 0) && ((int32_t)uVar7 <= (int32_t)uVar4))
                                    goto code_r0xffffffffc02b1681;
                                    iVar3 = -1;
                                    uVar8 = uVar1;
                                } while (*(uint32_t *)0xffffffff82b73430 <= uVar4);
                                while( true ) {
                                    uVar9 = (uint64_t)uVar4;
                                    cVar2 = sym.tb_empty_cpu(*(int64_t *)(arg1_00 + 0x10), uVar9);
                                    if ((cVar2 == '\0') &&
                                       (iVar5 = sym.tb_peek(*(undefined8 *)(arg1_00 + 0x10), uVar9, arg1_00 + 0x88, 
                                                            arg1_00 + 0x78), iVar5 != 0)) break;
                                    do {
                                        uVar4 = func_0xffffffff81712350
                                                          (0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, 
                                                           (int64_t)((int32_t)uVar9 + 1));
                                        if (((int32_t)uVar9 < (int32_t)uVar7) && ((int32_t)uVar7 <= (int32_t)uVar4))
                                        goto code_r0xffffffffc02b1681;
                                        uVar9 = 0xffffffff;
                                    } while (*(uint32_t *)0xffffffff82b73430 <= uVar4);
                                }
                                *(int64_t *)(arg1_00 + 0x18) = iVar5;
                                *(uint32_t *)(arg1_00 + 0x80) = uVar4;
                                uVar4 = sym.tb_event_size(iVar5);
                                if ((int32_t)uVar4 < 1) goto code_r0xffffffffc02b1681;
                                uVar9 = uVar4 + uStack_48;
                                if (arg3 < uVar9) goto code_r0xffffffffc02b1681;
                                uVar6 = sym.tb_event_data(*(int64_t *)(arg1_00 + 0x18));
                                iVar5 = func_0xffffffff81715e50(arg2 + uStack_48, uVar6, (uint64_t)uVar4);
                                if (iVar5 != 0) goto code_r0xffffffffc02b1681;
                                sym.tb_consume(*(undefined8 *)(arg1_00 + 0x10), *(undefined4 *)(arg1_00 + 0x80), 
                                               arg1_00 + 0x88, arg1_00 + 0x78);
                                uVar4 = *(int32_t *)(arg1_00 + 0x80) + 1;
                                *(uint32_t *)(arg1_00 + 0x80) = uVar4;
                                uStack_48 = uVar9;
                                if (arg3 < uVar9 + 0x20) goto code_r0xffffffffc02b1681;
                                if (uVar4 < *(uint32_t *)0xffffffff82b73430) break;
code_r0xffffffffc02b1898:
                                uVar7 = 0;
                                iVar3 = -1;
                            }
                        } while( true );
                    }
                    goto code_r0xffffffffc02b1678;
                }
                if ((*(uint8_t *)(arg1 + 0x49) & 8) != 0) {
                    uStack_48 = 0xfffffffffffffff5;
                    goto code_r0xffffffffc02b1681;
                }
                func_0xffffffff81d0db90(data.ffffffffc02d5180);
                iVar3 = sym.tb_wait(*(undefined8 *)(iVar5 + 0x10), 0xffffffff, 0);
                func_0xffffffff81d0ec10(data.ffffffffc02d5180);
            } while (iVar3 == 0);
            uStack_48 = (uint64_t)iVar3;
            goto code_r0xffffffffc02b1681;
        }
    }
code_r0xffffffffc02b1678:
    uStack_48 = 0;
code_r0xffffffffc02b1681:
    func_0xffffffff81d0db90(data.ffffffffc02d5180);
    return uStack_48;
}
