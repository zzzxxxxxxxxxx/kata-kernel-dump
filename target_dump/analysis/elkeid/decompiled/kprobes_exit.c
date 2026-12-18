// elkeid module kprobes_exit
// VA=0xffffffffc02d0cb0 body=0xffffffffc02d0cb0 size=48 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

void sym.kprobes_exit(void)
{
    code *pcVar1;
    code *pcVar2;
    
    pcVar2 = data.ffffffffc02d4500;
    do {
        if ((*(int64_t *)(pcVar2 + 0x18) != 0) &&
           (pcVar1 = *(code **)(*(int64_t *)(pcVar2 + 0x18) + 8), pcVar1 != (code *)0x0)) {
            (*pcVar1)();
        }
        pcVar2 = pcVar2 + -8;
    } while (pcVar2 != (code *)0xffffffffc02d44e0);
    return;
}
