// ===== fmmap_unregister_node (0xffffffffc0202430) body=0xffffffffc0202436 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

undefined8 fcn.ffffffffc0202436(int64_t arg1, int64_t arg_8h, int64_t arg_58h, int64_t arg_78h, int64_t arg_80h)
{
    int64_t *piVar1;
    int64_t *piVar2;
    char cVar3;
    int64_t iVar4;
    int64_t *piVar5;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    iVar4 = sym.find_tg_by_mmid(arg1);
    piVar5 = (int64_t *)**(int64_t **)(iVar4 + 8);
    piVar1 = *(int64_t **)(iVar4 + 8);
    do {
        piVar2 = piVar5;
        if (piVar1 == (int64_t *)(iVar4 + 8)) {
code_r0xffffffffc02024cd:
            func_0xffffffff81d0db90(0xffffffffc0204280);
            return 0;
        }
        piVar5 = piVar1 + -0xf;
        if (piVar1[-0xe] == arg1) {
            piVar1[-4] = 0;
            cVar3 = func_0xffffffff81729ec0(piVar1);
            if (cVar3 != '\0') {
                iVar4 = *piVar1;
                piVar2 = (int64_t *)piVar1[1];
                *(int64_t **)(iVar4 + 8) = piVar2;
                *piVar2 = iVar4;
            }
            *piVar1 = (int64_t)piVar1;
            piVar1[1] = (int64_t)piVar1;
            LOCK();
            iVar4 = *piVar5;
            *(int32_t *)piVar5 = (int32_t)*piVar5 + -1;
            UNLOCK();
            if ((int32_t)iVar4 == 1) {
                (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar5);
                sym.put_reg_node_pages(piVar5);
                func_0xffffffff812cf8c0(piVar5);
            }
            goto code_r0xffffffffc02024cd;
        }
        piVar5 = (int64_t *)*piVar2;
        piVar1 = piVar2;
    } while( true );
}

