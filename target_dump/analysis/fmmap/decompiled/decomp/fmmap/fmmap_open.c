// ===== fmmap_open (0xffffffffc0201220) body=0xffffffffc0201226 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

undefined8 fcn.ffffffffc0201226(undefined8 placeholder_0, int64_t arg2, int64_t arg_c8h)
{
    int64_t *piVar1;
    uint32_t *puVar2;
    int32_t *piVar3;
    uint32_t uVar4;
    undefined8 *puVar5;
    int64_t iVar6;
    int64_t *piVar7;
    char cVar8;
    int32_t iVar9;
    int32_t *piVar10;
    undefined8 uVar11;
    int64_t in_GS_OFFSET;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    puVar5 = *(undefined8 **)0xffffffffc0204270;
    do {
        if (puVar5 == (undefined8 *)0xffffffffc0204270) {
code_r0xffffffffc02012b0:
            piVar10 = (int32_t *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbd8, 0xdc0, 0x80);
            if (piVar10 == (int32_t *)0x0) {
                func_0xffffffff81d0db90(0xffffffffc0204280);
                uVar11 = 0xfffffff4;
            } else {
                iVar6 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                LOCK();
                piVar3 = (int32_t *)(*(int64_t *)(iVar6 + 0x4a8) + 0x8c);
                *piVar3 = *piVar3 + 1;
                UNLOCK();
                *(undefined8 *)(piVar10 + 0x10) = *(undefined8 *)(iVar6 + 0x4a8);
                piVar10[6] = -0x3fdfbd60;
                piVar10[7] = -1;
                iVar9 = func_0xffffffff81337040(piVar10 + 2, *(undefined8 *)(iVar6 + 0x4a8));
                piVar7 = *(int64_t **)0xffffffffc0204278;
                if (iVar9 == 0) {
                    *(uint64_t *)(piVar10 + 0x1e) = *(uint64_t *)(iVar6 + 0x560) & 0xffffffffffff;
                    piVar1 = (int64_t *)(piVar10 + 0x12);
                    cVar8 = func_0xffffffff81729e20(piVar1, piVar7, 0xffffffffc0204270);
                    if (cVar8 != '\0') {
                        *(int64_t **)0xffffffffc0204278 = piVar1;
                        piVar10[0x12] = -0x3fdfbd90;
                        piVar10[0x13] = -1;
                        *(int64_t **)(piVar10 + 0x14) = piVar7;
                        *piVar7 = (int64_t)piVar1;
                    }
                    *(int32_t **)(piVar10 + 0x16) = piVar10 + 0x16;
                    *(int32_t **)(piVar10 + 0x18) = piVar10 + 0x16;
                    iVar6 = *(int64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560);
                    *(int64_t *)(piVar10 + 0x1c) = iVar6;
                    LOCK();
                    puVar2 = (uint32_t *)(iVar6 + 0x28);
                    uVar4 = *puVar2;
                    *puVar2 = *puVar2 + 1;
                    UNLOCK();
                    if (uVar4 == 0) {
                        func_0xffffffff817159d0(iVar6 + 0x28, 2);
                    } else if ((int32_t)(uVar4 + 1 | uVar4) < 0) {
                        func_0xffffffff817159d0(iVar6 + 0x28, 1);
                    }
                    *(int32_t **)(arg2 + 200) = piVar10;
code_r0xffffffffc020128c:
                    func_0xffffffff811841f0(obj.__this_module);
                    LOCK();
                    *piVar10 = *piVar10 + 1;
                    UNLOCK();
                    func_0xffffffff81d0db90(0xffffffffc0204280);
                    uVar11 = 0;
                } else {
                    func_0xffffffff81d0db90(0xffffffffc0204280);
                    func_0xffffffff812dc810(piVar10);
                    uVar11 = 0xfffffff2;
                }
            }
            return uVar11;
        }
        piVar10 = (int32_t *)(puVar5 + -9);
        if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) == puVar5[6]) {
            if (piVar10 != (int32_t *)0x0) goto code_r0xffffffffc020128c;
            goto code_r0xffffffffc02012b0;
        }
        puVar5 = (undefined8 *)*puVar5;
    } while( true );
}

