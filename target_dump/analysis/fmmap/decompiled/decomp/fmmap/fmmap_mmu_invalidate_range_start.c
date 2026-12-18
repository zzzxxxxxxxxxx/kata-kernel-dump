// ===== fmmap_mmu_invalidate_range_start (0xffffffffc0202350) body=0xffffffffc0202356 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

undefined8 fcn.ffffffffc0202356(undefined8 placeholder_0, int64_t arg2)
{
    int32_t *piVar1;
    int32_t iVar2;
    int32_t *piVar3;
    int64_t *piVar4;
    char cVar5;
    int64_t iVar6;
    
    iVar6 = func_0xffffffff812f84e0(*(undefined8 *)arg2, *(undefined8 *)(arg2 + 8));
    if ((((iVar6 != 0) && (*(int32_t *)(arg2 + 0x1c) == 0)) && (*(int64_t *)(iVar6 + 0x78) == -0x3fdfbe20)) &&
       (piVar3 = *(int32_t **)(iVar6 + 0x90), piVar3 != (int32_t *)0x0)) {
        *(undefined8 *)(iVar6 + 0x90) = 0;
        piVar1 = piVar3 + 0x12;
        piVar3[8] = 0;
        piVar3[9] = 0;
        piVar3[10] = 0;
        piVar3[0xb] = 0;
        piVar3[0xc] = 0;
        piVar3[0xd] = 0;
        piVar3[0xe] = 0;
        piVar3[0xf] = 0;
        piVar3[0x10] = 0;
        piVar3[0x11] = 0;
        cVar5 = func_0xffffffff81729ec0(piVar1);
        if (cVar5 != '\0') {
            iVar6 = *(int64_t *)(piVar3 + 0x12);
            piVar4 = *(int64_t **)(piVar3 + 0x14);
            *(int64_t **)(iVar6 + 8) = piVar4;
            *piVar4 = iVar6;
        }
        *(int32_t **)(piVar3 + 0x12) = piVar1;
        *(int32_t **)(piVar3 + 0x14) = piVar1;
        piVar3[6] = 0;
        LOCK();
        iVar2 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar3);
            sym.put_reg_node_pages(piVar3);
            func_0xffffffff812cf8c0(piVar3);
        }
    }
    return 0;
}

