// ===== fmmap_do_release (0xffffffffc0202900) body=0xffffffffc0202906 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

// WARNING: Control flow encountered bad instruction data
// WARNING: [rz-ghidra] Removing arg arg_4h because it doesn't fit into ProtoModel

void fcn.ffffffffc0202906(int64_t arg1)
{
    int32_t *piVar1;
    int32_t iVar2;
    int64_t iVar3;
    int64_t iVar4;
    int64_t *piVar5;
    char cVar6;
    
    func_0xffffffff81d0ec10(0xffffffffc0204280);
    sym.fmmap_tg_cleanup_mapper(arg1, *(undefined8 *)(arg1 + 0x40));
    iVar3 = *(int64_t *)(arg1 + 0x68);
    if (iVar3 != 0) {
        sym.fmmap_tg_cleanup_reg(iVar3, *(undefined8 *)(arg1 + 0x40));
        LOCK();
        piVar1 = (int32_t *)(iVar3 + 4);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
            func_0xffffffff812cf8c0(iVar3);
        }
    }
    iVar3 = arg1 + 0x48;
    cVar6 = func_0xffffffff81729ec0(iVar3);
    if (cVar6 != '\0') {
        iVar4 = *(int64_t *)(arg1 + 0x48);
        piVar5 = *(int64_t **)(arg1 + 0x50);
        *(int64_t **)(iVar4 + 8) = piVar5;
        *piVar5 = iVar4;
    }
    iVar4 = *(int64_t *)(arg1 + 0x70);
    *(int64_t *)(arg1 + 0x48) = iVar3;
    *(int64_t *)(arg1 + 0x50) = iVar3;
    LOCK();
    piVar1 = (int32_t *)(iVar4 + 0x28);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
        func_0xffffffff810db5c0();
    } else if (iVar2 < 1) {
        func_0xffffffff817159d0(iVar4 + 0x28, 3);
    }
    func_0xffffffff81336b00(arg1 + 8, *(undefined8 *)(arg1 + 0x40));
    func_0xffffffff810db3f0(*(undefined8 *)(arg1 + 0x40));
    func_0xffffffff812cf8c0(arg1);
    // WARNING: Bad instruction - Truncating control flow here
    halt_baddata();
}

