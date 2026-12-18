// elkeid module filter_store
// VA=0xffffffffc02ce800 body=0xffffffffc02ce806 size=451 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: [rz-ghidra] Removing arg arg_4ch because it doesn't fit into ProtoModel

uint64_t fcn.ffffffffc02ce806(int64_t arg1, int64_t arg2)
{
    uint16_t *puVar1;
    uint8_t uVar2;
    uint16_t uVar3;
    int32_t iVar4;
    uint32_t uVar5;
    uint8_t *puVar6;
    int64_t unaff_RBX;
    int32_t iVar7;
    int64_t iVar8;
    uint64_t arg3;
    undefined8 in_XMM0_Qa;
    int64_t var_41h;
    
    iVar7 = (int32_t)arg2;
    if (0 < iVar7) {
        iVar4 = 0;
        puVar6 = (uint8_t *)arg1;
        do {
            if ((*(uint8_t *)((uint64_t)*puVar6 - 0x7df78160) & 0x20) == 0) {
                if (iVar7 <= iVar4) {
                    return 0xffffffea;
                }
                uVar2 = *(uint8_t *)(arg1 + iVar4);
                if (uVar2 != 0) {
                    if (uVar2 == 0x71) {
                        sym.del_all_execve_exe_allowlist();
                    } else if (uVar2 == 0x6e) {
                        sym.del_all_execve_argv_allowlist();
                    } else if (uVar2 == 0x2a) {
                        sym.print_execve_allowlist(0);
                    } else if (uVar2 == 0x2b) {
                        sym.print_argv_allowlist(0);
                    } else if (uVar2 == 0x61) {
                        sym.image_md5_clear();
                    } else if (uVar2 == 0x45) {
                        sym.image_md5_enum();
                    } else if (uVar2 == 0x43) {
                        sym.rule_clear.constprop.0(in_XMM0_Qa, -0x7df78160);
                    } else if (uVar2 == 0x65) {
                        sym.rule_enum.constprop.0();
                    } else if (uVar2 == 0x52) {
                        sym.smith_register_exec_load();
                    } else if (uVar2 == 0x55) {
                        sym.smith_unregister_exec_load();
                    } else if (1 < uVar2 - 0x41) {
                        puVar1 = (uint16_t *)(arg1 + 1 + (int64_t)iVar4);
                        if (uVar2 == 0x62) {
                            uVar3 = *puVar1;
                            arg3 = (uint64_t)uVar3;
                            if (iVar7 - iVar4 < (int32_t)(uint32_t)uVar3) goto code_r0xffffffffc02ce93d;
                            iVar8 = (int64_t)(int32_t)(uVar3 + 1);
                            if (0x3fe2 < (uint16_t)(uVar3 - 0x1d)) {
                                return arg3;
                            }
                        } else if ((uVar2 & 0xdf) == 0x44) {
                            iVar8 = 9;
                            arg3 = 8;
                        } else {
                            uVar5 = func_0xffffffff81cf36b0(puVar1, (int64_t)(iVar7 - iVar4));
                            arg3 = (uint64_t)uVar5;
                            if (0xff6 < uVar5 - 4) {
                                return arg3;
                            }
                            iVar8 = (int64_t)(int32_t)(uVar5 + 1);
                        }
                        iVar8 = func_0xffffffff812dc640(iVar8, 0x2dc0);
                        if (iVar8 == 0) {
                            return 0xfffffff4;
                        }
                        iVar8 = func_0xffffffff81d05fe0(iVar8, puVar1, (int64_t)(int32_t)arg3);
                        sym.filter_ioctl_internal((uint64_t)uVar2, iVar8, arg3, unaff_RBX);
                        return arg3;
                    }
                }
code_r0xffffffffc02ce93d:
                return arg2 & 0xffffffff;
            }
            iVar4 = iVar4 + 1;
            puVar6 = puVar6 + 1;
        } while (iVar7 != iVar4);
    }
    return 0xffffffea;
}
