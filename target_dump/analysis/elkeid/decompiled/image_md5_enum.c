// elkeid module image_md5_enum
// VA=0xffffffffc02cc090 body=0xffffffffc02cc096 size=280 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Control flow encountered bad instruction data
// WARNING: Possible PIC construction at 0xffffffffc02cc27d: Changing call to branch
// WARNING: Removing unreachable block (ram,0xffffffffc02cc282)
// WARNING: [rz-ghidra] Detected overlap for variable var_3ch

void fcn.ffffffffc02cc096(void)
{
    code cVar1;
    int32_t iVar2;
    undefined8 uVar3;
    code *pcVar4;
    int64_t iVar5;
    int64_t iVar6;
    uint64_t uVar7;
    int32_t iVar8;
    code *pcVar9;
    int64_t *piVar10;
    int64_t *piVar11;
    int64_t in_GS_OFFSET;
    int64_t var_a0h;
    int64_t var_5ch;
    int64_t var_54h;
    int64_t var_4ch;
    int64_t var_44h;
    undefined4 var_3ch;
    int64_t var_38h;
    
    var_38h = *(int64_t *)(in_GS_OFFSET + 0x20b70);
    uVar3 = func_0xffffffff81d12790(data.ffffffffc02d65f8);
    pcVar9 = data.ffffffffc02d65d8;
    pcVar4 = (code *)func_0xffffffff81cf1130();
    if (pcVar4 != (code *)0x0) {
        do {
            pcVar9 = pcVar4;
            var_5ch = 0;
            pcVar4 = pcVar9 + 0x28;
            var_54h = 0;
            var_4ch = 0;
            var_44h = 0;
            var_3ch = 0;
            piVar10 = &var_5ch;
            do {
                cVar1 = *pcVar4;
                piVar11 = (int64_t *)((int64_t)piVar10 + 2);
                pcVar4 = pcVar4 + 1;
                func_0xffffffff81cf90c0(piVar10, data.ffffffffc02e56c7, cVar1);
                piVar10 = piVar11;
            } while (piVar11 != (int64_t *)&var_3ch);
            func_0xffffffff811545a0
                      (data.ffffffffc02e56d4, data.ffffffffc02e56cd, pcVar9 + 0x22, *(undefined2 *)(pcVar9 + 0x20), 
                       &var_5ch, *(undefined8 *)(pcVar9 + 0x18), uVar3);
            pcVar4 = (code *)func_0xffffffff81cf15a0();
        } while (pcVar4 != (code *)0x0);
    }
    if (var_38h != *(int64_t *)(in_GS_OFFSET + 0x20b70)) {
        func_0xffffffff81d051b0();
        func_0xffffffff81d12790(data.ffffffffc02d6600);
        iVar5 = func_0xffffffff81cf1130(data.ffffffffc02d6618);
        if (iVar5 != 0) {
            iVar8 = 0;
            do {
                while (uVar3 = *(undefined8 *)(iVar5 + 0x18), pcVar9 != (code *)0x0) {
                    iVar2 = func_0xffffffff81cf3690(uVar3);
                    pcVar4 = pcVar9 + iVar8;
                    uVar7 = (uint64_t)(iVar2 + 1);
                    if ((int64_t)(pcVar4 + uVar7) < 0) {
                        halt_baddata();
                    }
                    if (CARRY8(uVar7, (uint64_t)pcVar4)) {
                        halt_baddata();
                    }
                    if (0x7fffffff < uVar7) {
    // WARNING: Does not return
                        pcVar4 = (code *)invalidInstructionException();
                        (*pcVar4)();
                    }
                    iVar6 = func_0xffffffff81715e50(pcVar4, uVar3);
                    if (iVar6 != 0) {
                        halt_baddata();
                    }
                    iVar8 = iVar8 + iVar2 + 1;
                    iVar5 = func_0xffffffff81cf15a0(iVar5);
                    if (iVar5 == 0) {
                        halt_baddata();
                    }
                }
                func_0xffffffff811545a0(data.ffffffffc02e6458, uVar3);
                iVar5 = func_0xffffffff81cf15a0(iVar5);
            } while (iVar5 != 0);
        }
    }
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}
