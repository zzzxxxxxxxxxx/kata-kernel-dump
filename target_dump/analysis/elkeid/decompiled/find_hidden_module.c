// elkeid module find_hidden_module
// VA=0xffffffffc02cb3c0 body=0xffffffffc02cb3c6 size=139 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

int64_t fcn.ffffffffc02cb3c6(int64_t arg1)
{
    undefined8 *puVar1;
    int64_t iVar2;
    int64_t iVar3;
    
    if (_data.ffffffffc02d65b0 != (undefined8 *)0x0) {
        func_0xffffffff81d12960(_data.ffffffffc02d65b0 + 2);
        iVar3 = 0;
        for (puVar1 = (undefined8 *)*_data.ffffffffc02d65b0; (_data.ffffffffc02d65b0 != puVar1 && (puVar1[-1] != 0));
            puVar1 = (undefined8 *)*puVar1) {
            if ((puVar1 + -1 != (int64_t *)0x0) &&
               (((iVar2 = puVar1[7], iVar2 != 0 && (*(uint64_t *)(iVar2 + 0x140) <= (uint64_t)arg1)) &&
                ((uint64_t)arg1 < *(uint64_t *)(iVar2 + 0x140) + (uint64_t)*(uint32_t *)(iVar2 + 0x148))))) {
                iVar3 = iVar2 + 0x18;
            }
        }
        func_0xffffffff81d12a00(_data.ffffffffc02d65b0 + 2, iVar3);
        return iVar3;
    }
    return 0;
}
