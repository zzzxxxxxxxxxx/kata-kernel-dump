### pgmap_array_has_entry @ 0xffff87ff81360960

bool pgmap_array_has_entry(long pfn)
{
    int64_t iVar1;
    
    iVar1 = sym.xa_load(0xffff87ff83605ca0, pfn);
    return iVar1 != 0;
}
