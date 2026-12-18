// elkeid module psad_ip4_check
// VA=0xffffffffc02cbad0 body=0xffffffffc02cbad6 size=74 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02cbad6(unsigned long arg1)
{
    uint32_t uVar1;
    uint32_t uVar2;
    uint32_t uVar3;
    uint32_t uVar4;
    
    if (_data.ffffffffc02d65e8 != 0) {
        uVar4 = 0;
        uVar3 = *(int32_t *)(_data.ffffffffc02d65e8 + 0x1c) - 1;
        do {
            while( true ) {
                uVar2 = uVar4 + uVar3 >> 1;
                uVar1 = *(uint32_t *)(*(int64_t *)(_data.ffffffffc02d65e8 + 0x10) + (uint64_t)uVar2 * 4);
                if (uVar1 == (uint32_t)arg1) {
                    return 1;
                }
                if ((uint32_t)arg1 < uVar1) break;
                uVar4 = uVar2 + 1;
                if (uVar3 < uVar4) {
                    return 0;
                }
            }
            uVar3 = uVar2 - 1;
        } while (uVar4 <= uVar3);
    }
    return 0;
}
