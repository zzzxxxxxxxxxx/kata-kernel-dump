// elkeid module trace_is_empty
// VA=0xffffffffc02b11f0 body=0xffffffffc02b11f6 size=87 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02b11f6(int64_t arg1, int64_t arg_10h)
{
    char cVar1;
    uint32_t uVar2;
    int32_t iVar3;
    
    iVar3 = 0;
    while( true ) {
        uVar2 = func_0xffffffff81712350(0xffffffff82b732a0, *(uint32_t *)0xffffffff82b73430, (int64_t)iVar3);
        if (*(uint32_t *)0xffffffff82b73430 <= uVar2) {
            return 1;
        }
        cVar1 = sym.tb_empty_cpu(*(int64_t *)(arg1 + 0x10), (uint64_t)uVar2);
        if (cVar1 == '\0') break;
        iVar3 = uVar2 + 1;
    }
    return 0;
}
