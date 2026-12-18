// elkeid module rule_check
// VA=0xffffffffc02cbf00 body=0xffffffffc02cbf06 size=386 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

bool fcn.ffffffffc02cbf06(int64_t arg1, int64_t arg2, int64_t arg3)
{
    int16_t iVar1;
    int16_t iVar2;
    undefined8 uVar3;
    int64_t *piVar4;
    int16_t iVar5;
    int16_t iVar6;
    int64_t *piVar7;
    int32_t iVar8;
    int64_t *piVar9;
    int32_t iVar10;
    bool bVar11;
    int64_t var_48h;
    int64_t var_40h;
    int64_t var_38h;
    
    uVar3 = func_0xffffffff81d12790(data.ffffffffc02d65f0);
    piVar4 = _data.ffffffffc02d65d0;
    if (arg1 != 0) {
        piVar7 = _data.ffffffffc02d65d0;
        if (_data.ffffffffc02d65d0 == (int64_t *)0x0) {
            bVar11 = false;
            goto code_r0xffffffffc02cc037;
        }
        do {
            while (piVar4 = piVar7, iVar10 = (int32_t)(int16_t)piVar4[0xd], (int32_t)arg2 == iVar10) {
                if ((int32_t)arg2 < 1) goto code_r0xffffffffc02cc022;
                piVar7 = piVar4 + 3;
                iVar8 = 0;
                piVar9 = (int64_t *)arg1;
code_r0xffffffffc02cbf85:
                iVar1 = (int16_t)piVar7[2];
                if ((iVar1 == 0) || (piVar7[1] == 0)) goto code_r0xffffffffc02cc003;
                iVar2 = (int16_t)piVar9[1];
                if ((iVar1 <= iVar2) && (0 < iVar2)) {
                    iVar5 = 0;
                    iVar6 = 0;
code_r0xffffffffc02cbfc0:
                    if (*(char *)(*piVar9 + (int64_t)iVar5) == *(char *)(piVar7[1] + (int64_t)iVar6)) {
                        iVar6 = iVar6 + 1;
                        iVar5 = iVar5 + 1;
                        if (iVar1 == iVar6) goto code_r0xffffffffc02cc003;
                    } else {
                        iVar6 = *(int16_t *)(*piVar7 + (int64_t)iVar6 * 2);
                    }
                    if (iVar2 <= iVar5) goto code_r0xffffffffc02cc054;
                    if (iVar6 == -1) {
                        iVar5 = iVar5 + 1;
                        if (iVar2 <= iVar5) goto code_r0xffffffffc02cc054;
                        iVar6 = 0;
                    }
                    goto code_r0xffffffffc02cbfc0;
                }
code_r0xffffffffc02cc054:
                if (iVar10 <= iVar8) goto code_r0xffffffffc02cc022;
                piVar7 = (int64_t *)*piVar4;
                piVar4 = (int64_t *)0x0;
                if (piVar7 == (int64_t *)0x0) goto code_r0xffffffffc02cc022;
            }
            piVar7 = (int64_t *)*piVar4;
        } while ((int64_t *)*piVar4 != (int64_t *)0x0);
code_r0xffffffffc02cc022:
        if (piVar4 != (int64_t *)0x0) {
            *(int64_t *)arg3 = piVar4[2];
        }
    }
    bVar11 = piVar4 != (int64_t *)0x0;
code_r0xffffffffc02cc037:
    func_0xffffffff81d12630(data.ffffffffc02d65f0, uVar3);
    return bVar11;
code_r0xffffffffc02cc003:
    iVar8 = iVar8 + 1;
    piVar7 = (int64_t *)((int64_t)piVar7 + 0x14);
    piVar9 = piVar9 + 2;
    if (iVar10 <= iVar8) goto code_r0xffffffffc02cc022;
    goto code_r0xffffffffc02cbf85;
}
