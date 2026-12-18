// elkeid module image_md5_check
// VA=0xffffffffc02cc390 body=0xffffffffc02cc396 size=212 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

bool fcn.ffffffffc02cc396(int64_t arg1)
{
    uint8_t uVar1;
    uint8_t uVar2;
    uint16_t uVar3;
    undefined8 uVar4;
    int64_t iVar5;
    uint64_t uVar6;
    bool bVar7;
    
    uVar4 = func_0xffffffff81d12790(data.ffffffffc02d65f8);
    if (arg1 == 0) {
        bVar7 = _data.ffffffffc02d65d8 != 0;
        func_0xffffffff81d12630(data.ffffffffc02d65f8, uVar4);
        return bVar7;
    }
    if (_data.ffffffffc02d65d8 != 0) {
        iVar5 = _data.ffffffffc02d65d8;
        do {
            if (*(uint64_t *)arg1 < *(uint64_t *)(iVar5 + 0x18)) {
code_r0xffffffffc02cc40c:
                iVar5 = *(int64_t *)(iVar5 + 0x10);
            } else {
                if (*(uint64_t *)arg1 <= *(uint64_t *)(iVar5 + 0x18)) {
                    uVar3 = *(uint16_t *)(arg1 + 8);
                    if (*(uint16_t *)(iVar5 + 0x20) <= uVar3) {
                        if (*(uint16_t *)(iVar5 + 0x20) < uVar3) goto code_r0xffffffffc02cc424;
                        if (uVar3 == 0) {
code_r0xffffffffc02cc444:
                            *(undefined4 *)(arg1 + 10) = *(undefined4 *)(iVar5 + 0x22);
                            *(undefined2 *)(arg1 + 0xe) = *(undefined2 *)(iVar5 + 0x26);
                            func_0xffffffff81d12630(data.ffffffffc02d65f8, uVar4);
                            return true;
                        }
                        uVar6 = 0;
                        while( true ) {
                            uVar1 = *(uint8_t *)(arg1 + 0x10 + uVar6);
                            uVar2 = *(uint8_t *)(iVar5 + 0x28 + uVar6);
                            if (uVar1 < uVar2) break;
                            if (uVar2 < uVar1) goto code_r0xffffffffc02cc424;
                            uVar6 = uVar6 + 1;
                            if (uVar3 == uVar6) goto code_r0xffffffffc02cc444;
                        }
                    }
                    goto code_r0xffffffffc02cc40c;
                }
code_r0xffffffffc02cc424:
                iVar5 = *(int64_t *)(iVar5 + 8);
            }
        } while (iVar5 != 0);
    }
    func_0xffffffff81d12630(data.ffffffffc02d65f8, uVar4);
    return false;
}
