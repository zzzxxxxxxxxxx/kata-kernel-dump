// ===== fmmap_remap_node (0xffffffffc0201ce0) body=0xffffffffc0201ce6 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

int64_t fcn.ffffffffc0201ce6
                  (int64_t arg1, int64_t arg_8h, int64_t arg_48h, int64_t arg_58h, int64_t arg_60h, int64_t arg_78h)
{
    undefined8 *puVar1;
    undefined8 uVar2;
    undefined8 *puVar3;
    int64_t *piVar4;
    char cVar5;
    int32_t iVar6;
    int64_t iVar7;
    uint64_t *puVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    int32_t *piVar11;
    undefined8 *puVar12;
    int64_t iVar13;
    int64_t iVar14;
    uint64_t uVar15;
    int64_t in_GS_OFFSET;
    int64_t var_38h;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    iVar7 = sym.find_tg_by_mmid(*(undefined8 *)arg1);
    if (iVar7 == 0) {
        func_0xffffffff811545a0(0xffffffffc02062c8, 0x12f, *(undefined8 *)arg1);
        func_0xffffffff81d0db90(0xffffffffc0204280);
    } else {
        iVar13 = *(int64_t *)arg1;
        for (puVar1 = *(undefined8 **)(iVar7 + 8); (undefined8 *)(iVar7 + 8) != puVar1; puVar1 = (undefined8 *)*puVar1)
        {
            piVar11 = (int32_t *)(puVar1 + -0xf);
            if (iVar13 == puVar1[-0xe]) {
                LOCK();
                *piVar11 = *piVar11 + 1;
                UNLOCK();
                if (piVar11 != (int32_t *)0x0) {
                    iVar7 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                    if (puVar1[-4] == *(int64_t *)(iVar7 + 0x4a8)) {
                        func_0xffffffff811545a0(0xffffffffc0206338, 0x13c);
code_r0xffffffffc020202d:
                        iVar13 = -0xe;
                    } else {
                        LOCK();
                        iVar6 = *(int32_t *)(puVar1 + -0xc);
                        if (iVar6 == 0) {
                            *(int32_t *)(puVar1 + -0xc) = 1;
                            iVar6 = 0;
                        }
                        UNLOCK();
                        iVar13 = -0x10;
                        if (iVar6 == 0) {
                            uVar15 = *(uint64_t *)(arg1 + 8);
                            iVar14 = puVar1[-1];
                            puVar8 = (uint64_t *)func_0xffffffff812f84e0(*(undefined8 *)(iVar7 + 0x4a8), uVar15);
                            if (((puVar8 != (uint64_t *)0x0) && (*puVar8 <= uVar15)) &&
                               (puVar8[0xf] == 0xffffffffc02041e0)) {
                                uVar15 = uVar15 + 0x1000;
                                iVar14 = iVar14 + -1;
                            }
                            uVar9 = puVar1[-1] * 0x1000 + -1 + *(int64_t *)(arg1 + 8);
                            puVar8 = (uint64_t *)
                                     func_0xffffffff812f84e0
                                               (*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), uVar9);
                            if (((puVar8 != (uint64_t *)0x0) && (*puVar8 <= uVar9)) &&
                               (puVar8[0xf] == 0xffffffffc02041e0)) {
                                iVar14 = iVar14 + -1;
                            }
                            iVar13 = 0;
                            if (iVar14 != 0) {
                                iVar14 = iVar14 << 0xc;
                                uVar9 = func_0xffffffff812cffe0(0, uVar15, iVar14, 3, 0x100001, 0);
                                uVar10 = 0x7ffffffff000;
                                if (((**(uint64_t **)(in_GS_OFFSET + 0x31f80) & 0x20000000) != 0) &&
                                   (uVar10 = 0xffffe000,
                                   (*(uint8_t *)((int64_t)*(uint64_t **)(in_GS_OFFSET + 0x31f80) + 0x4d3) & 8) != 0)) {
                                    uVar10 = 0xc0000000;
                                }
                                if (uVar10 <= uVar9) {
                                    func_0xffffffff811545a0(0xffffffffc0206378, 0x158);
                                    goto code_r0xffffffffc020202d;
                                }
                                func_0xffffffff81d0f850
                                          (*(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8) + 0xb0);
                                puVar8 = (uint64_t *)
                                         func_0xffffffff812f84e0
                                                   (*(undefined8 *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8), 
                                                    uVar15);
                                if ((puVar8 != (uint64_t *)0x0) && (uVar15 < *puVar8)) {
                                    puVar8 = (uint64_t *)0x0;
                                }
                                puVar8[4] = puVar8[4] | 0x4060000;
                                puVar8[0xf] = 0xffffffffc02041e0;
                                puVar8[0x12] = (uint64_t)piVar11;
                                iVar7 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x4a8);
                                *(int32_t *)(iVar7 + 0xe8) = *(int32_t *)(iVar7 + 0xe8) + 1;
                                func_0xffffffff811483d0();
                                iVar7 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                                uVar2 = *(undefined8 *)(iVar7 + 0x4a8);
                                puVar1[-10] = puVar8;
                                puVar1[-0xb] = uVar2;
                                uVar2 = *(undefined8 *)(arg1 + 8);
                                puVar1[-8] = uVar15;
                                puVar1[-9] = uVar2;
                                puVar1[-7] = iVar14;
                                iVar6 = func_0xffffffff812f24b0(puVar8[2], uVar15, iVar14, sym.fmmap_apply_pte, puVar8);
                                iVar13 = (int64_t)iVar6;
                                if (iVar13 == 0) {
                                    puVar3 = *(undefined8 **)0xffffffffc0204270;
                                    goto joined_r0xffffffffc0201fc3;
                                }
                                func_0xffffffff811545a0(0xffffffffc02063a8, 0x176, iVar13);
                            }
                        }
                    }
                    LOCK();
                    iVar6 = *piVar11;
                    *piVar11 = *piVar11 + -1;
                    UNLOCK();
                    if (iVar6 == 1) {
                        (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar11);
                        sym.put_reg_node_pages(piVar11);
                        func_0xffffffff812cf8c0(piVar11);
                    }
                    goto code_r0xffffffffc0201db6;
                }
                iVar13 = *(int64_t *)arg1;
                break;
            }
        }
        func_0xffffffff811545a0(0xffffffffc0206300, 0x136, iVar13);
        func_0xffffffff81d0db90(0xffffffffc0204280);
    }
    return -0xe;
joined_r0xffffffffc0201fc3:
    if (puVar3 == (undefined8 *)0xffffffffc0204270) {
        puVar12 = (undefined8 *)0x0;
code_r0xffffffffc0201fe1:
        piVar4 = (int64_t *)puVar12[0xc];
        puVar3 = puVar1 + -6;
        cVar5 = func_0xffffffff81729e20(puVar3, piVar4);
        if (cVar5 != '\0') {
            puVar12[0xc] = puVar3;
            puVar1[-5] = piVar4;
            puVar1[-6] = puVar12 + 0xb;
            *piVar4 = (int64_t)puVar3;
        }
code_r0xffffffffc0201db6:
        func_0xffffffff81d0db90(0xffffffffc0204280);
        return iVar13;
    }
    puVar12 = puVar3 + -9;
    if ((*(uint64_t *)(iVar7 + 0x560) & 0xffffffffffff) == puVar3[6]) goto code_r0xffffffffc0201fe1;
    puVar3 = (undefined8 *)*puVar3;
    goto joined_r0xffffffffc0201fc3;
}

