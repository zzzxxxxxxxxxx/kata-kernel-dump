// ===== vmm_default_reg (0xffffffffc02010f0) body=0xffffffffc02010f6 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

uint64_t fcn.ffffffffc02010f6(void)
{
    uint64_t uVar1;
    int64_t iVar2;
    int64_t in_GS_OFFSET;
    
    uVar1 = *(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560);
    iVar2 = func_0xffffffff81cdb6f0(0xffffffffc0204030, 0, 0xffff, 0xcc0);
    if (-1 < (int32_t)iVar2) {
        return iVar2 << 0x30 | uVar1 & 0xffffffffffff;
    }
    return (int64_t)(int32_t)iVar2;
}

