// elkeid module filter_ioctl
// VA=0xffffffffc02ce9d0 body=0xffffffffc02ce9d6 size=827 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Variable defined which should be unmapped: var_2ch
// WARNING: [rz-ghidra] Detected overlap for variable var_28h
// WARNING: [rz-ghidra] Detected overlap for variable var_24h
// WARNING: [rz-ghidra] Removing arg arg_4ch because it doesn't fit into ProtoModel

undefined8 fcn.ffffffffc02ce9d6(unsigned long arg1, int64_t arg2)
{
    int32_t *piVar1;
    uint32_t uVar2;
    int32_t iVar3;
    uint64_t uVar4;
    undefined8 uVar5;
    uint64_t in_RCX;
    int64_t iVar6;
    uint32_t uVar7;
    undefined *puVar8;
    undefined *puVar9;
    int64_t *piVar10;
    int64_t iVar11;
    int64_t in_GS_OFFSET;
    uint8_t uVar12;
    undefined8 in_XMM0_Qa;
    undefined4 uStack_30;
    int64_t var_2ch;
    uint32_t var_24h;
    int64_t var_20h;
    
    uVar12 = 0;
    uVar2 = (uint32_t)arg1;
    uVar7 = uVar2 + 0x2ff24100;
    var_20h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    var_2ch._0_4_ = 0;
    if ((int32_t)uVar7 < 1) goto code_r0xffffffffc02cecb3;
    if (uVar7 == 0x71) {
        uVar5 = sym.del_all_execve_exe_allowlist();
    } else if (uVar7 == 0x6e) {
        uVar5 = sym.del_all_execve_argv_allowlist();
    } else if (uVar7 == 0x2a) {
        uVar5 = sym.print_execve_allowlist(arg2);
    } else if (uVar7 == 0x2b) {
        uVar5 = sym.print_argv_allowlist(arg2);
    } else if (uVar7 == 0x61) {
        uVar5 = sym.image_md5_clear();
    } else if (uVar7 == 0x43) {
        uVar5 = sym.rule_clear.constprop.0(in_XMM0_Qa, arg2);
    } else if (uVar7 == 0x52) {
        uVar5 = sym.smith_register_exec_load();
    } else if (uVar7 == 0x55) {
        uVar5 = sym.smith_unregister_exec_load();
    } else if ((uVar7 == 0x4e) && (arg2 == 0)) {
        sym.psad_ip4_clear();
        sym.psad_ip6_clear();
        uVar5 = 0;
    } else {
        if ((uVar2 + 0x2ff240bf < 2) || (uVar7 == 99)) {
            var_2ch._0_4_ = 0x20;
            uVar4 = 0x20;
            iVar11 = 0;
        } else if (uVar7 == 0x62) {
            iVar11 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
            *(int32_t *)(iVar11 + 0xafc) = *(int32_t *)(iVar11 + 0xafc) + 1;
            if (arg2 < 0) {
code_r0xffffffffc02cecac:
                *(int32_t *)(iVar11 + 0xafc) = *(int32_t *)(iVar11 + 0xafc) + -1;
                goto code_r0xffffffffc02cecb3;
            }
            puVar8 = (undefined *)arg2;
            piVar10 = &var_2ch;
            for (iVar6 = 2; iVar6 != 0; iVar6 = iVar6 + -1) {
                *(undefined *)piVar10 = *puVar8;
                puVar8 = puVar8 + 1;
                piVar10 = (int64_t *)((int64_t)piVar10 + 1);
            }
            *(int32_t *)(iVar11 + 0xafc) = *(int32_t *)(iVar11 + 0xafc) + -1;
            in_RCX = 0;
            if (0x3fff < (uint32_t)var_2ch) goto code_r0xffffffffc02cecb3;
            if ((uint32_t)var_2ch < 0x1d) goto code_r0xffffffffc02cecb3;
            uVar4 = (uint64_t)(int32_t)(uint32_t)var_2ch;
            iVar11 = 0;
        } else if ((uVar2 & 0xffffffdf) == 0xd00dbf44) {
            var_2ch._0_4_ = 8;
            uVar4 = 8;
            iVar11 = 0;
        } else if (uVar7 == 0x4e) {
            iVar11 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
            *(int32_t *)(iVar11 + 0xafc) = *(int32_t *)(iVar11 + 0xafc) + 1;
            if (arg2 < 0) goto code_r0xffffffffc02cecac;
            puVar8 = (undefined *)arg2;
            puVar9 = (undefined *)((int64_t)&var_2ch + 4);
            for (iVar6 = 8; iVar6 != 0; iVar6 = iVar6 + -1) {
                *puVar9 = *puVar8;
                puVar8 = puVar8 + 1;
                puVar9 = puVar9 + 1;
            }
            *(int32_t *)(iVar11 + 0xafc) = *(int32_t *)(iVar11 + 0xafc) + -1;
            in_RCX = (uint64_t)var_2ch._4_4_;
            if ((var_2ch._4_4_ != 4) && (var_2ch._4_4_ != 10)) goto code_r0xffffffffc02cecb3;
            if (var_24h == 0) goto code_r0xffffffffc02cecee;
            if (0xfffff < var_24h) goto code_r0xffffffffc02cecb3;
            iVar11 = 0x18;
            iVar3 = var_24h * 4;
            if (var_2ch._4_4_ != 4) {
                iVar3 = var_24h << 4;
            }
            var_2ch._0_4_ = iVar3 + 0x20;
            uVar4 = (uint64_t)(int32_t)(uint32_t)var_2ch;
        } else {
            var_2ch._0_4_ = func_0xffffffff8173a9e0(arg2, 0xffa);
            if ((int32_t)(uint32_t)var_2ch < 4) goto code_r0xffffffffc02cecb3;
            uVar4 = (uint64_t)(int32_t)(uint32_t)var_2ch;
            iVar11 = 0;
        }
        if ((int64_t)(uVar4 + arg2) < 0) goto code_r0xffffffffc02cecb3;
        if (CARRY8(uVar4, arg2)) goto code_r0xffffffffc02cecb3;
        iVar6 = func_0xffffffff812dc640((int64_t)(int32_t)((uint32_t)var_2ch + 1), 0x2dc0);
        if (iVar6 == 0) {
            uVar5 = 0xfffffff4;
        } else {
            puVar8 = (undefined *)(iVar6 + iVar11);
            piVar1 = (int32_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0xafc);
            *piVar1 = *piVar1 + 1;
            in_RCX = (uint64_t)(int32_t)((uint32_t)var_2ch - (int32_t)iVar11);
            if ((-1 < (int64_t)(arg2 + in_RCX)) && (!CARRY8(arg2, in_RCX))) {
                for (; in_RCX != 0; in_RCX = in_RCX - 1) {
                    *puVar8 = *(undefined *)arg2;
                    arg2 = (int64_t)(arg2 + (uint64_t)uVar12 * -2 + 1);
                    puVar8 = puVar8 + (uint64_t)uVar12 * -2 + 1;
                }
                in_RCX = 0;
            }
            piVar1 = (int32_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0xafc);
            *piVar1 = *piVar1 + -1;
            if (in_RCX != 0) {
                func_0xffffffff812dc810(iVar6);
                goto code_r0xffffffffc02cecb3;
            }
            uVar5 = sym.filter_ioctl_internal
                              ((uint64_t)uVar7, iVar6, (uint64_t)(uint32_t)var_2ch, 
                               CONCAT44((uint32_t)var_2ch, uStack_30));
        }
    }
    while (var_20h != *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        func_0xffffffff81d051b0();
code_r0xffffffffc02cecee:
        if ((int32_t)in_RCX == 4) {
            sym.psad_ip4_clear();
        } else {
            sym.psad_ip6_clear();
        }
code_r0xffffffffc02cecb3:
        uVar5 = 0xffffffea;
    }
    return uVar5;
}
