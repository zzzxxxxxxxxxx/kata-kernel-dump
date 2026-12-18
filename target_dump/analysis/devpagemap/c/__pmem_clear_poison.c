### __pmem_clear_poison @ 0xffff87ff81873cf6

// WARNING: [rz-ghidra] Removing arg arg_348h because it doesn't fit into ProtoModel
// WARNING: [rz-ghidra] Detected overlap for variable var_88h

int64_t __pmem_clear_poison(void *pmem, long offset, long len)
{
    int32_t iVar1;
    int64_t iVar2;
    uint64_t uVar3;
    int64_t in_stack_00000008;
    
    if (*(int64_t *)((int64_t)pmem + 0x120) != 0) {
        uVar3 = (uint64_t)(*(int64_t *)pmem + offset) >> 0xc;
        iVar1 = sym.dev_pagemap_ensure_lazy
                          (*(int64_t *)((int64_t)pmem + 0x120), uVar3, 
                           (*(int64_t *)pmem + offset + 0xfffU + (len & 0xffffffffU) >> 0xc) - uVar3);
        if (iVar1 != 0) {
            return (int64_t)iVar1;
        }
    }
    iVar2 = sym.nvdimm_clear_poison(in_stack_00000008);
    if (iVar2 < 1) {
        return iVar2;
    }
    sym.is_vmalloc_addr(*(undefined8 *)((int64_t)pmem + 0x18));
    sym.arch_invalidate_pmem(*(int64_t *)((int64_t)pmem + 0x18) + offset, len & 0xffffffff);
    return iVar2;
}
