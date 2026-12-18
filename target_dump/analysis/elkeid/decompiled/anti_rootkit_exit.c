// elkeid module anti_rootkit_exit
// VA=0xffffffffc02cb390 body=0xffffffffc02cb396 size=33 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Control flow encountered bad instruction data

void fcn.ffffffffc02cb396(void)
{
    if ((_data.ffffffffc02d6598 != 0) && (_data.ffffffffc02d6598 < 0xfffffffffffff001)) {
    // WARNING: Bad instruction - Truncating control flow here
        halt_baddata();
    }
    return;
}
