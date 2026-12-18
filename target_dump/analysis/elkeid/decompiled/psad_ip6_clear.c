// elkeid module psad_ip6_clear
// VA=0xffffffffc02cbc00 body=0xffffffffc02cbc06 size=75 (Ghidra/rizin rz-ghidra on elkeid_synth_fixed.elf)
// NOTE: pseudocode is inferred; names/structs are not recovered (unknown types remain).

// WARNING: Removing unreachable block (ram,0xffffffffc02cbc28)
// WARNING: Removing unreachable block (ram,0xffffffffc02cbc1d)

undefined8 fcn.ffffffffc02cbc06(void)
{
    int64_t iVar1;
    
    iVar1 = _data.ffffffffc02d65e0;
    if (_data.ffffffffc02d65e0 != 0) {
        LOCK();
        _data.ffffffffc02d65e0 = 0;
        UNLOCK();
        func_0xffffffff8117b660(iVar1, sym.psad_free_list_rcu);
        return 1;
    }
    return 0;
}
