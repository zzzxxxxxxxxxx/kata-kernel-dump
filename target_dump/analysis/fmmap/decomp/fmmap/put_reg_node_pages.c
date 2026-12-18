// ===== put_reg_node_pages (0xffffffffc0201c20) body=0xffffffffc0201c26 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

void fcn.ffffffffc0201c26(int64_t arg1, int64_t arg_70h)
{
    int32_t *piVar1;
    char cVar2;
    undefined8 *puVar3;
    uint64_t uVar4;
    int32_t iVar5;
    int64_t var_18h;
    
    if (*(int64_t *)(arg1 + 0x70) == 0) {
        return;
    }
    uVar4 = 0;
    iVar5 = 0;
    do {
        while( true ) {
            puVar3 = (undefined8 *)(*(int64_t *)(uVar4 * 0x10 + 0x88 + arg1) * 0x40 + *(int64_t *)0xffffffff8234c5b8);
            if ((puVar3[1] & 1) != 0) {
                puVar3 = (undefined8 *)(puVar3[1] - 1);
            }
            if ((((uint32_t)((uint64_t)*puVar3 >> 0x37) & 7) != 4) ||
               (cVar2 = func_0xffffffff8135fd00(puVar3, 1), cVar2 == '\0')) break;
code_r0xffffffffc0201c40:
            iVar5 = iVar5 + 1;
            uVar4 = (uint64_t)iVar5;
            if (*(uint64_t *)(arg1 + 0x70) <= uVar4) {
                return;
            }
        }
        LOCK();
        piVar1 = (int32_t *)((int64_t)puVar3 + 0x34);
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (*piVar1 != 0) goto code_r0xffffffffc0201c40;
        func_0xffffffff812bca50();
        iVar5 = iVar5 + 1;
        uVar4 = (uint64_t)iVar5;
        if (*(uint64_t *)(arg1 + 0x70) <= uVar4) {
            return;
        }
    } while( true );
}

