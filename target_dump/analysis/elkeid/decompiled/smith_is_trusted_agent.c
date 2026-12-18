// elkeid module smith_is_trusted_agent
// VA=0xffffffffc02d0680 body=0xffffffffc02d0686 size=104 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02d0686(int64_t arg1)
{
    int64_t iVar1;
    char cVar2;
    int32_t iVar3;
    undefined8 uVar4;
    int32_t iVar5;
    int64_t in_GS_OFFSET;
    
    cVar2 = func_0xffffffff810ec0e0(0x10);
    uVar4 = 0;
    if ((cVar2 != '\0') && (*(int64_t *)arg1 != 0)) {
        iVar1 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
        iVar5 = 0;
        while( true ) {
            iVar3 = func_0xffffffff81cf35b0(iVar1 + 0x750);
            if (iVar3 == 0) break;
            iVar5 = iVar5 + 1;
            if (*(int64_t *)(arg1 + (int64_t)iVar5 * 8) == 0) {
                return 0;
            }
        }
        uVar4 = 1;
    }
    return uVar4;
}
