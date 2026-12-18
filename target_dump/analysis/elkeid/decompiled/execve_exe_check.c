// elkeid module execve_exe_check
// VA=0xffffffffc02cbc50 body=0xffffffffc02cbc56 size=153 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02cbc56(unsigned long arg1, unsigned long arg2, int64_t arg3)
{
    undefined8 uVar1;
    int64_t iVar2;
    undefined8 uVar3;
    
    if ((((arg1 == 0) || (0xfffffffffffff000 < arg1)) || ((int32_t)arg2 == 0)) || (arg3 == 0)) {
        return 0;
    }
    if ((((int32_t)arg2 != 2) || (*(char *)arg1 != '-')) || (uVar3 = 0, 1 < (uint8_t)(*(char *)(arg1 + 1) - 0x31U))) {
        uVar1 = func_0xffffffff81d12790(data.ffffffffc02d6608);
        for (iVar2 = _data.ffffffffc02d6620; iVar2 != 0; iVar2 = *(int64_t *)(iVar2 + 8)) {
            while ((uint64_t)arg3 < *(uint64_t *)(iVar2 + 0x20)) {
                iVar2 = *(int64_t *)(iVar2 + 0x10);
                if (iVar2 == 0) goto code_r0xffffffffc02cbcae;
            }
            if ((uint64_t)arg3 <= *(uint64_t *)(iVar2 + 0x20)) {
                uVar3 = 1;
                goto code_r0xffffffffc02cbcb0;
            }
        }
code_r0xffffffffc02cbcae:
        uVar3 = 0;
code_r0xffffffffc02cbcb0:
        func_0xffffffff81d12630(data.ffffffffc02d6608, uVar1);
    }
    return uVar3;
}
