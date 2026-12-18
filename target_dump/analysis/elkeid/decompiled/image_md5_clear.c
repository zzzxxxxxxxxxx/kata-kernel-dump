// elkeid module image_md5_clear
// VA=0xffffffffc02cd780 body=0xffffffffc02cd786 size=487 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

undefined8 fcn.ffffffffc02cd786(undefined8 param_1, int64_t param_2)
{
    int64_t iVar1;
    int64_t iVar2;
    int64_t iVar3;
    int64_t iVar4;
    undefined8 uVar5;
    
    uVar5 = func_0xffffffff81d127d0(data.ffffffffc02d65f8);
    iVar4 = _data.ffffffffc02d65d8;
    if (_data.ffffffffc02d65d8 != 0) {
        iVar1 = *(int64_t *)(_data.ffffffffc02d65d8 + 0x10);
        if (iVar1 != 0) {
            iVar2 = *(int64_t *)(iVar1 + 0x10);
            if (iVar2 != 0) {
                iVar3 = *(int64_t *)(iVar2 + 0x10);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                iVar3 = *(int64_t *)(iVar2 + 8);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                func_0xffffffff812dc810(iVar2);
            }
            iVar2 = *(int64_t *)(iVar1 + 8);
            if (iVar2 != 0) {
                iVar3 = *(int64_t *)(iVar2 + 0x10);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                iVar3 = *(int64_t *)(iVar2 + 8);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                func_0xffffffff812dc810(iVar2);
            }
            func_0xffffffff812dc810(iVar1);
        }
        iVar1 = *(int64_t *)(iVar4 + 8);
        if (iVar1 != 0) {
            iVar2 = *(int64_t *)(iVar1 + 0x10);
            if (iVar2 != 0) {
                iVar3 = *(int64_t *)(iVar2 + 0x10);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                iVar3 = *(int64_t *)(iVar2 + 8);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                func_0xffffffff812dc810(iVar2);
            }
            iVar2 = *(int64_t *)(iVar1 + 8);
            if (iVar2 != 0) {
                iVar3 = *(int64_t *)(iVar2 + 0x10);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                iVar3 = *(int64_t *)(iVar2 + 8);
                if (iVar3 != 0) {
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 0x10), param_2);
                    sym.clear_rb_hash(*(int64_t *)(iVar3 + 8), param_2);
                    func_0xffffffff812dc810(iVar3);
                }
                func_0xffffffff812dc810(iVar2);
            }
            func_0xffffffff812dc810(iVar1);
        }
        func_0xffffffff812dc810(iVar4);
    }
    _data.ffffffffc02d65d8 = 0;
    func_0xffffffff81d12650(data.ffffffffc02d65f8, uVar5);
    return 0;
}
