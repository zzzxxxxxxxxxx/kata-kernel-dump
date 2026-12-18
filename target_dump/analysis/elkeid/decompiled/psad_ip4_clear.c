// elkeid module psad_ip4_clear
// VA=0xffffffffc02cbbb0 body=0xffffffffc02cbbb6 size=75 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Removing unreachable block (ram,0xffffffffc02cbbd8)
// WARNING: Removing unreachable block (ram,0xffffffffc02cbbcd)

undefined8 fcn.ffffffffc02cbbb6(void)
{
    int64_t iVar1;
    
    iVar1 = _data.ffffffffc02d65e8;
    if (_data.ffffffffc02d65e8 != 0) {
        LOCK();
        _data.ffffffffc02d65e8 = 0;
        UNLOCK();
        func_0xffffffff8117b660(iVar1, sym.psad_free_list_rcu);
        return 1;
    }
    return 0;
}
