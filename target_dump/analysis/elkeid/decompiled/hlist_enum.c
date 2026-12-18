// elkeid module hlist_enum
// VA=0xffffffffc02d0430 body=0xffffffffc02d0436 size=96 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

void fcn.ffffffffc02d0436(int64_t arg1, int64_t arg2)
{
    int64_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    int64_t iVar4;
    
    iVar2 = *(int64_t *)(arg1 + 0x20);
    iVar4 = 0;
    do {
        piVar1 = (int64_t *)(iVar2 + iVar4 * 0x10);
        piVar3 = (int64_t *)*piVar1;
        if (piVar1 != piVar3) {
            do {
                (*(code *)arg2)(piVar3);
                iVar2 = *(int64_t *)(arg1 + 0x20);
                piVar3 = (int64_t *)*piVar3;
            } while (piVar3 != (int64_t *)(iVar2 + iVar4 * 0x10));
        }
        iVar4 = iVar4 + 1;
    } while ((int32_t)iVar4 <= (int32_t)(uint32_t)*(uint16_t *)(arg1 + 0x12));
    return;
}
