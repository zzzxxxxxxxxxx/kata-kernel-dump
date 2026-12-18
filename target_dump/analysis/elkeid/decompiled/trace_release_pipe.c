// elkeid module trace_release_pipe
// VA=0xffffffffc02b1020 body=0xffffffffc02b1026 size=156 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02b1026(undefined8 placeholder_0, int64_t arg2, int64_t arg_c8h)
{
    int64_t *piVar1;
    int64_t iVar2;
    int64_t *piVar3;
    char cVar4;
    undefined8 uVar5;
    
    piVar1 = *(int64_t **)(arg2 + 200);
    if (piVar1 == (int64_t *)0x0) {
        uVar5 = 0xfffffff7;
    } else {
        sym.tb_wake_up(piVar1[2]);
        func_0xffffffff81d0ec10(data.ffffffffc02d5180);
        cVar4 = func_0xffffffff81729ec0(piVar1);
        if (cVar4 != '\0') {
            iVar2 = *piVar1;
            piVar3 = (int64_t *)piVar1[1];
            *(int64_t **)(iVar2 + 8) = piVar3;
            *piVar3 = iVar2;
        }
        _data.ffffffffc02d61e0 = _data.ffffffffc02d61e0 + -1;
        *piVar1 = -0x2152ffffffffff00;
        piVar1[1] = -0x2152fffffffffede;
        *(undefined8 *)(arg2 + 200) = 0;
        func_0xffffffff812dc810(piVar1);
        func_0xffffffff81d0db90(data.ffffffffc02d5180);
        func_0xffffffff81183540(data.ffffffffc02d5d00);
        uVar5 = 0;
    }
    return uVar5;
}
