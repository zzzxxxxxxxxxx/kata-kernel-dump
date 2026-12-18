// elkeid module execve_argv_check
// VA=0xffffffffc02cbcf0 body=0xffffffffc02cbcf6 size=147 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02cbcf6(unsigned long arg1, unsigned long arg2)
{
    uint64_t uVar1;
    undefined8 uVar2;
    int64_t iVar3;
    undefined8 uVar4;
    
    if (((arg1 == 0) || (0xfffffffffffff000 < arg1)) || ((int32_t)arg2 == 0)) {
        return 0;
    }
    if ((((int32_t)arg2 != 2) || (*(char *)arg1 != '-')) || (uVar4 = 0, 1 < (uint8_t)(*(char *)(arg1 + 1) - 0x31U))) {
        uVar1 = sym.hash_murmur_OAAT64(arg1, arg2);
        uVar2 = func_0xffffffff81d12790(data.ffffffffc02d6600);
        for (iVar3 = _data.ffffffffc02d6618; iVar3 != 0; iVar3 = *(int64_t *)(iVar3 + 8)) {
            while (uVar1 < *(uint64_t *)(iVar3 + 0x20)) {
                iVar3 = *(int64_t *)(iVar3 + 0x10);
                if (iVar3 == 0) goto code_r0xffffffffc02cbd4c;
            }
            if (uVar1 <= *(uint64_t *)(iVar3 + 0x20)) {
                uVar4 = 1;
                goto code_r0xffffffffc02cbd4e;
            }
        }
code_r0xffffffffc02cbd4c:
        uVar4 = 0;
code_r0xffffffffc02cbd4e:
        func_0xffffffff81d12630(data.ffffffffc02d6600, uVar2);
    }
    return uVar4;
}
