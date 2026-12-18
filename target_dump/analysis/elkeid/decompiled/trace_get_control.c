// elkeid module trace_get_control
// VA=0xffffffffc02b1250 body=0xffffffffc02b1256 size=523 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Control flow encountered bad instruction data

undefined8 fcn.ffffffffc02b1256(int64_t arg1, int64_t arg2)
{
    int64_t iVar1;
    undefined8 *puVar2;
    char cVar3;
    int32_t iVar4;
    undefined8 *puVar5;
    uint64_t uVar6;
    int64_t in_GS_OFFSET;
    
    iVar4 = func_0xffffffff81cf35b0(*(undefined8 *)arg2, data.ffffffffc02e5035);
    if (iVar4 == 0) {
        iVar4 = sym.smith_is_trusted_agent(-0x3fd2aec0);
        if ((iVar4 != 0) &&
           (puVar5 = (undefined8 *)func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbb0, 0xdc0, 0x90),
           puVar5 != (undefined8 *)0x0)) {
            puVar5[2] = _data.ffffffffc02d61d8;
            uVar6 = func_0xffffffff813c49f0(data.ffffffffc02e5070, data.ffffffffc02d4560, puVar5, 0x20002);
            if (uVar6 < 0xfffffffffffff001) {
                *(uint32_t *)(uVar6 + 0x14) = *(uint32_t *)(uVar6 + 0x14) | 1;
                iVar4 = func_0xffffffff8138eee0(0x80002);
                if (iVar4 < 0) {
                    *(undefined8 *)(uVar6 + 200) = 0;
                    func_0xffffffff8136abd0(uVar6);
                    func_0xffffffff812dc810(puVar5);
                } else {
                    iVar1 = *(int64_t *)(in_GS_OFFSET + 0x31f80);
                    *(undefined4 *)(puVar5 + 0xe) = *(undefined4 *)(iVar1 + 0x520);
                    puVar5[4] = *(undefined8 *)(iVar1 + 0x750);
                    puVar5[5] = *(undefined8 *)(iVar1 + 0x758);
                    iVar1 = *(int64_t *)(*(int64_t *)(iVar1 + 0x7a8) + 8);
                    puVar5[6] = *(undefined8 *)(iVar1 + 0x41);
                    puVar5[7] = *(undefined8 *)(iVar1 + 0x49);
                    puVar5[8] = *(undefined8 *)(iVar1 + 0x51);
                    puVar5[9] = *(undefined8 *)(iVar1 + 0x59);
                    puVar5[10] = *(undefined8 *)(iVar1 + 0x61);
                    puVar5[0xb] = *(undefined8 *)(iVar1 + 0x69);
                    puVar5[0xc] = *(undefined8 *)(iVar1 + 0x71);
                    puVar5[0xd] = *(undefined8 *)(iVar1 + 0x79);
                    func_0xffffffff81d0ec10(data.ffffffffc02d5180);
                    puVar2 = _data.ffffffffc02d5178;
                    _data.ffffffffc02d61e0 = _data.ffffffffc02d61e0 + 1;
                    cVar3 = func_0xffffffff81729e20(puVar5, _data.ffffffffc02d5178, data.ffffffffc02d5170);
                    if (cVar3 != '\0') {
                        _data.ffffffffc02d5178 = puVar5;
                        *puVar5 = data.ffffffffc02d5170;
                        puVar5[1] = puVar2;
                        *puVar2 = puVar5;
                    }
                    func_0xffffffff81d0db90(data.ffffffffc02d5180);
                    func_0xffffffff8138ea10(iVar4, uVar6);
                    func_0xffffffff811841f0(data.ffffffffc02d5d00);
                }
            } else {
                func_0xffffffff812dc810(puVar5);
            }
        }
    // WARNING: Bad instruction - Truncating control flow here
        halt_baddata();
    }
    return 0;
}
