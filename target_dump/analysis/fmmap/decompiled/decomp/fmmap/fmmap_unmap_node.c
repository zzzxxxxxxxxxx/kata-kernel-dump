// ===== fmmap_unmap_node (0xffffffffc0202510) body=0xffffffffc0202516 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

int64_t fcn.ffffffffc0202516(int64_t arg1)
{
    undefined8 *puVar1;
    int64_t *piVar2;
    uint64_t uVar3;
    int64_t iVar4;
    int64_t *piVar5;
    code *pcVar6;
    char cVar7;
    int32_t iVar8;
    uint64_t *puVar9;
    int64_t *piVar10;
    int64_t iVar11;
    int64_t in_GS_OFFSET;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    for (puVar1 = *(undefined8 **)0xffffffffc0204270; puVar1 != (undefined8 *)0xffffffffc0204270;
        puVar1 = (undefined8 *)*puVar1) {
        if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) == puVar1[6]) {
            if (puVar1 != (undefined8 *)0x48) {
                piVar2 = (int64_t *)puVar1[2];
                goto joined_r0xffffffffc0202593;
            }
            break;
        }
    }
code_r0xffffffffc02027b9:
    func_0xffffffff811545a0(0xffffffffc0206408, 0x194, arg1);
code_r0xffffffffc0202786:
    iVar11 = -0xe;
code_r0xffffffffc02026f3:
    func_0xffffffff81d0db90(0xffffffffc0204280);
    return iVar11;
joined_r0xffffffffc0202593:
    if (puVar1 + 2 == piVar2) goto code_r0xffffffffc02027b9;
    piVar10 = piVar2 + -9;
    if (arg1 == piVar2[-3]) {
        if (piVar10 != (int64_t *)0x0) {
            func_0xffffffff81d0f850(*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
            uVar3 = piVar2[-2];
            iVar11 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
            puVar9 = (uint64_t *)func_0xffffffff812f84e0(*(undefined8 *)(iVar11 + 0x4a8), uVar3);
            if ((puVar9 == (uint64_t *)0x0) || (uVar3 < *puVar9)) {
                iVar11 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                *(int32_t *)(iVar11 + 0xe8) = *(int32_t *)(iVar11 + 0xe8) + 1;
                func_0xffffffff811483d0(iVar11 + 0xb0);
                func_0xffffffff811545a0(0xffffffffc0206440, 0x19c, piVar2[-2]);
                goto code_r0xffffffffc0202786;
            }
            if ((int64_t *)puVar9[0x12] != piVar10) {
    // WARNING: Does not return
                pcVar6 = (code *)invalidInstructionException();
                (*pcVar6)();
            }
            puVar9[0x12] = 0;
            iVar11 = *(int64_t *)(iVar11 + 0x4a8);
            *(int32_t *)(iVar11 + 0xe8) = *(int32_t *)(iVar11 + 0xe8) + 1;
            func_0xffffffff811483d0(iVar11 + 0xb0);
            iVar8 = func_0xffffffff812fb5f0(piVar2[-2], piVar2[-1]);
            iVar11 = (int64_t)iVar8;
            if (iVar11 != 0) {
                func_0xffffffff811545a0(0xffffffffc0206470, 0x1a7);
            }
            piVar2[-5] = 0;
            piVar2[-4] = 0;
            piVar2[-3] = 0;
            piVar2[-2] = 0;
            piVar2[-1] = 0;
            cVar7 = func_0xffffffff81729ec0(piVar2);
            if (cVar7 != '\0') {
                iVar4 = *piVar2;
                piVar5 = (int64_t *)piVar2[1];
                *(int64_t **)(iVar4 + 8) = piVar5;
                *piVar5 = iVar4;
            }
            *piVar2 = (int64_t)piVar2;
            piVar2[1] = (int64_t)piVar2;
            *(undefined4 *)(piVar2 + -6) = 0;
            LOCK();
            iVar4 = *piVar10;
            *(int32_t *)piVar10 = (int32_t)*piVar10 + -1;
            UNLOCK();
            if ((int32_t)iVar4 == 1) {
                (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar10);
                sym.put_reg_node_pages(piVar10);
                func_0xffffffff812cf8c0(piVar10);
            }
            goto code_r0xffffffffc02026f3;
        }
        goto code_r0xffffffffc02027b9;
    }
    piVar2 = (int64_t *)*piVar2;
    goto joined_r0xffffffffc0202593;
}

