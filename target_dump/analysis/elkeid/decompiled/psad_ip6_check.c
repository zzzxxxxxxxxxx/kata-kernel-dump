// elkeid module psad_ip6_check
// VA=0xffffffffc02cbb20 body=0xffffffffc02cbb26 size=81 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02cbb26(int64_t arg1)
{
    uint32_t uVar1;
    uint32_t uVar2;
    int64_t iVar3;
    
    if (_data.ffffffffc02d65e0 == 0) {
        return 0;
    }
    uVar1 = *(uint32_t *)(_data.ffffffffc02d65e0 + 0x1c);
    do {
        uVar1 = uVar1 - 1 >> 1;
        iVar3 = 0;
        while( true ) {
            uVar2 = *(uint32_t *)((uint64_t)uVar1 * 0x10 + *(int64_t *)(_data.ffffffffc02d65e0 + 0x10) + iVar3);
            if ((*(uint32_t *)(arg1 + iVar3) < uVar2) || (uVar2 < *(uint32_t *)(arg1 + iVar3))) break;
            iVar3 = iVar3 + 4;
            if (iVar3 == 0x10) {
                return 1;
            }
        }
    } while( true );
}
