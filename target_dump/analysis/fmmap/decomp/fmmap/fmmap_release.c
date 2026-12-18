// ===== fmmap_release (0xffffffffc02029e0) body=0xffffffffc02029e6 =====
// source: fmmap_fixed_decomp.c (fixed synthetic ELF, rz-ghidra)

undefined8 fcn.ffffffffc02029e6(undefined8 placeholder_0, int64_t arg2)
{
    int32_t iVar1;
    int32_t *piVar2;
    
    piVar2 = *(int32_t **)(arg2 + 200);
    func_0xffffffff81183540(obj.__this_module);
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) {
        return 0;
    }
    sym.fmmap_do_release(piVar2);
    return 0;
}

