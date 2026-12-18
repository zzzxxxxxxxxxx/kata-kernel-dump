// ===== find_or_create_self_tg (0xffffffffc0201190) body=0xffffffffc0201196 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

void fcn.ffffffffc0201196(void)
{
    undefined8 *puVar1;
    int64_t iVar2;
    undefined8 *puVar3;
    int64_t in_GS_OFFSET;
    
    puVar1 = *(undefined8 **)0xffffffffc0204270;
    do {
        if (puVar1 == (undefined8 *)0xffffffffc0204270) {
            puVar3 = (undefined8 *)0x0;
code_r0xffffffffc02011ee:
            iVar2 = func_0xffffffff812dbff0(*(undefined8 *)0xffffffff8234fbc8, 0xdc0, 0x18);
            if (iVar2 == 0) {
                return;
            }
            *(int64_t *)(iVar2 + 8) = iVar2 + 8;
            *(int64_t *)(iVar2 + 0x10) = iVar2 + 8;
            LOCK();
            *(int32_t *)(iVar2 + 4) = *(int32_t *)(iVar2 + 4) + 1;
            UNLOCK();
            puVar3[0xd] = iVar2;
            return;
        }
        puVar3 = puVar1 + -9;
        if ((*(uint64_t *)(*(int64_t *)(in_GS_OFFSET + 0x31f80) + 0x560) & 0xffffffffffff) == puVar1[6]) {
            if ((puVar3 != (undefined8 *)0x0) && (puVar1[4] != 0)) {
                return;
            }
            goto code_r0xffffffffc02011ee;
        }
        puVar1 = (undefined8 *)*puVar1;
    } while( true );
}

