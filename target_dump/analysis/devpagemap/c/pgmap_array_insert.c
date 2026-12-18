### pgmap_array_insert @ 0xffff87ff81360980

// WARNING: [rz-ghidra] Detected overlap for variable var_70h
// WARNING: [rz-ghidra] Detected overlap for variable var_5fh

int64_t pgmap_array_insert(void *range, void *pgmap)
{
    uint64_t uVar1;
    
    uVar1 = sym.xa_store_range(0xffff87ff83605ca0, *(uint64_t *)range >> 0xc, *(uint64_t *)((int64_t)range + 8) >> 0xc, 
                               pgmap, 0xcc0);
    if ((((uint32_t)uVar1 & 3) == 2) && (0xffffffffffffc005 < uVar1)) {
        return (int64_t)uVar1 >> 2;
    }
    return 0;
}
