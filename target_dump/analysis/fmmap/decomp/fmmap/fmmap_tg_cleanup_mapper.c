// ===== fmmap_tg_cleanup_mapper (0xffffffffc0202100) body=0xffffffffc0202106 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

void fcn.ffffffffc0202106(int64_t arg1, int64_t arg2)
{
    int64_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    code *pcVar4;
    int64_t *piVar5;
    char cVar6;
    int64_t *piVar7;
    int64_t var_48h;
    
    piVar7 = (int64_t *)**(int64_t **)(arg1 + 0x58);
    piVar1 = *(int64_t **)(arg1 + 0x58);
    while( true ) {
        piVar5 = piVar7;
        if (piVar1 == (int64_t *)(arg1 + 0x58)) {
            return;
        }
        piVar7 = piVar1 + -9;
        if (piVar1[-5] != arg2) break;
        func_0xffffffff81d0f850(piVar1[-5] + 0xb0);
        *(undefined8 *)(piVar1[-4] + 0x90) = 0;
        *(int32_t *)(piVar1[-5] + 0xe8) = *(int32_t *)(piVar1[-5] + 0xe8) + 1;
        func_0xffffffff811483d0();
        piVar1[-5] = 0;
        piVar1[-4] = 0;
        piVar1[-3] = 0;
        piVar1[-2] = 0;
        piVar1[-1] = 0;
        cVar6 = func_0xffffffff81729ec0(piVar1);
        if (cVar6 != '\0') {
            iVar2 = *piVar1;
            piVar3 = (int64_t *)piVar1[1];
            *(int64_t **)(iVar2 + 8) = piVar3;
            *piVar3 = iVar2;
        }
        *piVar1 = (int64_t)piVar1;
        piVar1[1] = (int64_t)piVar1;
        *(undefined4 *)(piVar1 + -6) = 0;
        LOCK();
        iVar2 = *piVar7;
        *(int32_t *)piVar7 = (int32_t)*piVar7 + -1;
        UNLOCK();
        if ((int32_t)iVar2 == 1) {
            (**(code **)(*(int64_t *)0xffffffffc0204260 + 8))(piVar7);
            sym.put_reg_node_pages(piVar7);
            func_0xffffffff812cf8c0(piVar7);
        }
        piVar7 = (int64_t *)*piVar5;
        piVar1 = piVar5;
    }
    // WARNING: Does not return
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
}

