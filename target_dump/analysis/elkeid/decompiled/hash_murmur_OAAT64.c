// elkeid module hash_murmur_OAAT64
// VA=0xffffffffc02d0630 body=0xffffffffc02d0636 size=67 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

void fcn.ffffffffc02d0636(unsigned long arg1, int64_t arg2)
{
    unsigned long uVar1;
    
    if (0 < (int32_t)arg2) {
        uVar1 = arg1 + (int64_t)(int32_t)arg2;
        do {
            arg1 = arg1 + 1;
        } while (uVar1 != arg1);
    }
    return;
}
