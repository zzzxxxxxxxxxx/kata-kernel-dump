// ===== fmmap_tg_cleanup_reg (0xffffffffc0202280) body=0xffffffffc0202286 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

void fcn.ffffffffc0202286(int64_t arg1, int64_t arg2)
{
    int64_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    int64_t *piVar4;
    char cVar5;
    int64_t *piVar6;
    int64_t var_78h;
    
    piVar6 = (int64_t *)**(int64_t **)(arg1 + 8);
    piVar1 = *(int64_t **)(arg1 + 8);
    while (piVar4 = piVar6, piVar1 != (int64_t *)(arg1 + 8)) {
        piVar6 = piVar1 + -0xf;
        if ((piVar1[-4] == arg2) || (piVar1[-0xb] == arg2)) {
            piVar1[-4] = 0;
            cVar5 = func_0xffffffff81729ec0(piVar1);
            if (cVar5 != '\0') {
                iVar2 = *piVar1;
                piVar3 = (int64_t *)piVar1[1];
                *(int64_t **)(iVar2 + 8) = piVar3;
                *piVar3 = iVar2;
            }
            *piVar1 = (int64_t)piVar1;
            piVar1[1] = (int64_t)piVar1;
            LOCK();
            iVar2 = *piVar6;
            *(int32_t *)piVar6 = (int32_t)*piVar6 + -1;
            UNLOCK();
            if ((int32_t)iVar2 == 1) {
                (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar6);
                sym.put_reg_node_pages(piVar6);
                func_0xffffffff812cf8c0(piVar6);
            }
        }
        piVar6 = (int64_t *)*piVar4;
        piVar1 = piVar4;
    }
    return;
}

