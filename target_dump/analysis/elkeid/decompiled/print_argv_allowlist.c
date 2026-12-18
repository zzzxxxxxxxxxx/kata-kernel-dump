// elkeid module print_argv_allowlist
// VA=0xffffffffc02cc1b0 body=0xffffffffc02cc1b6 size=235 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

int32_t sym.print_argv_allowlist(int64_t arg1)
{
    undefined8 uVar1;
    code *pcVar2;
    int32_t iVar3;
    undefined8 uVar4;
    int64_t iVar5;
    int64_t iVar6;
    uint64_t uVar7;
    int32_t iVar8;
    uint64_t uVar9;
    int64_t var_a0h;
    
    uVar4 = func_0xffffffff81d12790(data.ffffffffc02d6600);
    iVar5 = func_0xffffffff81cf1130(data.ffffffffc02d6618);
    if (iVar5 == 0) {
        iVar8 = 0;
    } else {
        iVar8 = 0;
        do {
            while (uVar1 = *(undefined8 *)(iVar5 + 0x18), arg1 != 0) {
                iVar3 = func_0xffffffff81cf3690(uVar1);
                uVar9 = iVar8 + arg1;
                uVar7 = (uint64_t)(iVar3 + 1);
                if (((int64_t)(uVar7 + uVar9) < 0) || (CARRY8(uVar7, uVar9))) goto code_r0xffffffffc02cc272;
                if (0x7fffffff < uVar7) {
    // WARNING: Does not return
                    pcVar2 = (code *)invalidInstructionException();
                    (*pcVar2)();
                }
                iVar6 = func_0xffffffff81715e50(uVar9, uVar1);
                if (iVar6 != 0) goto code_r0xffffffffc02cc272;
                iVar8 = iVar8 + iVar3 + 1;
                iVar5 = func_0xffffffff81cf15a0(iVar5);
                if (iVar5 == 0) goto code_r0xffffffffc02cc272;
            }
            func_0xffffffff811545a0(data.ffffffffc02e6458, uVar1);
            iVar5 = func_0xffffffff81cf15a0(iVar5);
        } while (iVar5 != 0);
    }
code_r0xffffffffc02cc272:
    func_0xffffffff81d12630(data.ffffffffc02d6600, uVar4);
    return iVar8;
}
