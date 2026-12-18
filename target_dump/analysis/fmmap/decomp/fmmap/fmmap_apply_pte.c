// ===== fmmap_apply_pte (0xffffffffc02013f0) body=0xffffffffc02013f6 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

undefined8 fcn.ffffffffc02013f6(int64_t arg1, int64_t arg2, int64_t arg3)
{
    int64_t iVar1;
    uint64_t uVar2;
    uint64_t uVar3;
    uint64_t uVar4;
    
    iVar1 = *(int64_t *)(arg3 + 0x90);
    uVar3 = arg2 - *(int64_t *)(iVar1 + 0x30);
    if (((int64_t)uVar3 < 0) || ((uVar3 & 0xfff) != 0)) {
        func_0xffffffff811545a0(0xffffffffc0206190, 0xd3);
    } else {
        if (iVar1 != 0) {
            uVar2 = *(uint64_t *)(arg3 + 0x18);
            uVar3 = *(int64_t *)((uVar3 >> 0xc) * 0x10 + 0x88 + iVar1) << 0xc;
            if (uVar2 == 0) {
                uVar2 = uVar3 & *(uint64_t *)0xffffffff8234f8a0;
            } else {
                uVar4 = (uint64_t)((uint32_t)uVar2 & 1);
                if (uVar4 != 0) {
                    uVar2 = uVar2 & *(uint64_t *)0xffffffff82b72f78;
                }
                uVar2 = (uVar4 - 1 ^ uVar3) & *(uint64_t *)0xffffffff8234f8a0 & 0xfffffffffffff000 | uVar2;
            }
            func_0xffffffff81069950(arg1, uVar2 | 0x200);
            return 0;
        }
        func_0xffffffff811545a0(0xffffffffc02061b0, 0xd8);
    }
    return 0xfffffff2;
}

