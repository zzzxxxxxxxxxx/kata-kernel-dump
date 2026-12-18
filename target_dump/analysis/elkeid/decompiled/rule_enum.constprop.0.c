// elkeid module rule_enum.constprop.0
// VA=0xffffffffc02cbd90 body=0xffffffffc02cbd96 size=184 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Control flow encountered bad instruction data

void fcn.ffffffffc02cbd96(void)
{
    code *pcVar1;
    code *pcVar2;
    int64_t *piVar3;
    int32_t iVar4;
    code *pcVar5;
    code *pcVar6;
    
    func_0xffffffff81d12790(data.ffffffffc02d65f0);
    func_0xffffffff811545a0(data.ffffffffc02e5690, data.ffffffffc02d65d0);
    if (_data.ffffffffc02d65d0 != (int64_t *)0x0) {
        piVar3 = _data.ffffffffc02d65d0;
        iVar4 = 0;
        do {
            pcVar2 = *(code **)((int64_t)piVar3 + 0x5c);
            pcVar1 = (code *)piVar3[9];
            pcVar6 = *(code **)((int64_t)piVar3 + 0x34);
            pcVar5 = (code *)piVar3[4];
            if (pcVar2 == (code *)0x0) {
                pcVar2 = data.ffffffffc02e5689;
            }
            if (pcVar1 == (code *)0x0) {
                pcVar1 = data.ffffffffc02e5689;
            }
            if (pcVar6 == (code *)0x0) {
                pcVar6 = data.ffffffffc02e5689;
            }
            if (pcVar5 == (code *)0x0) {
                pcVar5 = data.ffffffffc02e5689;
            }
            func_0xffffffff811545a0
                      (data.ffffffffc02e56ac, iVar4, piVar3 + 2, (int32_t)(int16_t)piVar3[0xd], pcVar5, pcVar6, pcVar1, 
                       pcVar2);
            piVar3 = (int64_t *)*piVar3;
            iVar4 = iVar4 + 1;
        } while (piVar3 != (int64_t *)0x0);
    }
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}
