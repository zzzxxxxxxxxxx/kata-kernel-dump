// ===== fmmap_ioctl (0xffffffffc02027d0) body=0xffffffffc02027d6 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

// WARNING: Control flow encountered bad instruction data
// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

undefined8 fcn.ffffffffc02027d6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    int32_t *piVar1;
    int32_t iVar2;
    char cVar3;
    int64_t iVar4;
    undefined8 uVar5;
    uint32_t uVar6;
    int64_t *piVar7;
    int64_t *piVar8;
    int64_t *piVar9;
    int64_t *piVar10;
    int64_t in_GS_OFFSET;
    int64_t var_50h;
    int64_t var_40h;
    int64_t var_38h;
    int64_t var_27h;
    int64_t var_18h;
    
    piVar7 = &var_50h;
    piVar8 = &var_50h;
    piVar9 = &var_50h;
    piVar10 = &var_50h;
    var_18h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    if (*(int64_t *)(*(int64_t *)(arg1 + 200) + 0x70) != *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560)) {
        uVar5 = 0xffffffffffffffea;
        piVar10 = (int64_t *)arg1;
        goto code_r0xffffffffc020287f;
    }
    uVar6 = (uint32_t)arg2;
    if (uVar6 == 0x6d02) {
        iVar4 = func_0xffffffff81715de0(&var_50h, arg3, 0x10);
        if (iVar4 == 0) {
            uVar5 = sym.fmmap_remap_node.constprop.0();
            goto code_r0xffffffffc020287f;
        }
    } else if (uVar6 < 0x6d03) {
        if (uVar6 == 0x6d00) {
            piVar9 = &var_40h;
            iVar4 = func_0xffffffff81715de0(piVar9, arg3, 0x28);
            if (iVar4 == 0) {
                uVar5 = sym.fmmap_register_node(arg3, var_38h, (char)var_27h != '\0');
                piVar10 = (int64_t *)arg3;
                goto code_r0xffffffffc020287f;
            }
        } else {
            if (uVar6 != 0x6d01) goto code_r0xffffffffc0202878;
            iVar4 = func_0xffffffff81715de0(&var_50h, arg3, 8);
            piVar9 = piVar7;
            if (iVar4 == 0) {
                uVar5 = sym.fmmap_unregister_node();
                piVar10 = (int64_t *)var_50h;
                goto code_r0xffffffffc020287f;
            }
        }
    } else {
        if (uVar6 != 0x6d03) {
code_r0xffffffffc0202878:
            uVar5 = 0xfffffffffffffdfd;
            piVar10 = (int64_t *)arg1;
            goto code_r0xffffffffc020287f;
        }
        iVar4 = func_0xffffffff81715de0(&var_50h, arg3, 8);
        piVar9 = piVar8;
        if (iVar4 == 0) {
            uVar5 = sym.fmmap_unmap_node();
            piVar10 = (int64_t *)var_50h;
            goto code_r0xffffffffc020287f;
        }
    }
    uVar5 = 0xfffffffffffffff2;
    piVar10 = piVar9;
code_r0xffffffffc020287f:
    if (var_18h == *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        return uVar5;
    }
    func_0xffffffff81d051b0();
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    sym.fmmap_tg_cleanup_mapper(piVar10, piVar10[8]);
    iVar4 = piVar10[0xd];
    if (iVar4 != 0) {
        sym.fmmap_tg_cleanup_reg(iVar4, piVar10[8]);
        LOCK();
        piVar1 = (int32_t *)(iVar4 + 4);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            func_0xffffffff812cf8c0(iVar4);
        }
    }
    piVar9 = piVar10 + 9;
    cVar3 = func_0xffffffff81729ec0(piVar9);
    if (cVar3 != '\0') {
        iVar4 = piVar10[9];
        piVar7 = (int64_t *)piVar10[10];
        *(int64_t **)(iVar4 + 8) = piVar7;
        *piVar7 = iVar4;
    }
    iVar4 = piVar10[0xe];
    piVar10[9] = (int64_t)piVar9;
    piVar10[10] = (int64_t)piVar9;
    LOCK();
    piVar1 = (int32_t *)(iVar4 + 0x28);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
        func_0xffffffff810db5c0();
    } else if (iVar2 < 1) {
        func_0xffffffff817159d0(iVar4 + 0x28, 3);
    }
    func_0xffffffff81336b00(piVar10 + 1, piVar10[8]);
    func_0xffffffff810db3f0(piVar10[8]);
    func_0xffffffff812cf8c0(piVar10);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

