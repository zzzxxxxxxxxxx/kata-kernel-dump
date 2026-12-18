// ===== fmmap_find_special_page (0xffffffffc0201140) body=0xffffffffc0201146 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

int64_t fcn.ffffffffc0201146(int64_t arg1, int64_t arg2)
{
    int64_t iVar1;
    uint64_t uVar2;
    
    iVar1 = *(int64_t *)(arg1 + 0x90);
    if (iVar1 != 0) {
        uVar2 = arg2 - *(int64_t *)(iVar1 + 0x30);
        if ((-1 < (int64_t)uVar2) && ((uVar2 & 0xfff) == 0)) {
            return *(int64_t *)((uVar2 >> 0xc) * 0x10 + 0x88 + iVar1) * 0x40 + *(int64_t *)0xffffffff8234c5b8;
        }
        func_0xffffffff811545a0(0xffffffffc0206190, 0x104);
    }
    return 0;
}

