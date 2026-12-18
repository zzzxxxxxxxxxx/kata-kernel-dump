// elkeid module trace_set_control
// VA=0xffffffffc02b10c0 body=0xffffffffc02b10c6 size=290 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02b10c6(int64_t arg1, int64_t arg2)
{
    int32_t iVar1;
    int64_t iVar2;
    undefined8 uVar3;
    code *pcVar4;
    int32_t iVar5;
    
    iVar1 = func_0xffffffff81cf35b0(*(undefined8 *)arg2, data.ffffffffc02e5035);
    if (iVar1 == 0) {
        iVar1 = 0;
        iVar2 = 0;
        do {
            if ((*(uint8_t *)((uint64_t)*(uint8_t *)(arg1 + iVar2) - 0x7df78160) & 0x20) == 0) {
                if (*(char *)(arg1 + (int32_t)iVar2) == 'O') {
                    func_0xffffffff81d0ec10(data.ffffffffc02d5180);
                    func_0xffffffff811545a0(data.ffffffffc02e5738, _data.ffffffffc02d61e0);
                    iVar5 = 0;
                    pcVar4 = _data.ffffffffc02d5170;
                    if (_data.ffffffffc02d5170 != data.ffffffffc02d5170) {
                        do {
                            iVar5 = iVar1 + 1;
                            func_0xffffffff811545a0
                                      (data.ffffffffc02e5043, iVar5, *(undefined4 *)(pcVar4 + 0x70), pcVar4 + 0x20, 
                                       pcVar4 + 0x30);
                            pcVar4 = *(code **)pcVar4;
                            iVar1 = iVar5;
                        } while (pcVar4 != data.ffffffffc02d5170);
                    }
                    if (_data.ffffffffc02d61e0 == iVar5) {
                        func_0xffffffff81d0db90(data.ffffffffc02d5180);
                    } else {
                        func_0xffffffff811545a0(data.ffffffffc02e5054, iVar5);
                        func_0xffffffff81d0db90(data.ffffffffc02d5180);
                    }
                    return 0;
                }
                break;
            }
            iVar2 = iVar2 + 1;
        } while (iVar2 != 0x1000);
        iVar1 = sym.smith_is_trusted_agent(-0x3fd2aec0);
        if (iVar1 != 0) {
    // WARNING: Could not recover jumptable at 0xffffffffc02b11dd. Too many branches
    // WARNING: Treating indirect jump as call
            uVar3 = (*_data.ffffffffc02d5cb8)(arg1, 0x1000);
            return uVar3;
        }
    }
    return 0;
}
